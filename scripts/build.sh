#!/bin/sh
# Build ZyperOS for the Powkiddy X35S: fetch ZyperOS's release, put the port
# in, build the card image in Docker (ZyperOS's own plastron), and pack the
# release's files into out/.
#
#   scripts/build.sh [<owner/repo>]
#
# <owner/repo>: the GitHub repository whose releases the handheld's System
# Update will read (GITHUB_REPOSITORY in a workflow). Needs Docker, git,
# curl, python3, make, a C compiler, xz, openssl 3 and shasum; an arm64
# machine, as ZyperOS's own builds are made on (its small cores build in
# arm64 containers). The first build takes hours and about 25 GB.
#
# UPDATE_SIGNING_KEY_FILE: the private key that signs System Update's lists
# (its public half in keys/). Without it the image is built and no update
# files are made.
set -eu
HERE=$(cd "$(dirname "$0")/.." && pwd)
REPO=${1:-${GITHUB_REPOSITORY:-}}
WORK=${WORK:-$HERE/work}
OUT=${OUT:-$HERE/out}

eval "$(sh "$HERE/scripts/versions.sh")"
. "$HERE/config.env"
echo "build: ZyperOS $TAG as the X35S's $VERSION"

mkdir -p "$WORK" "$OUT"
ZY=$WORK/zyperos
rm -rf "$ZY"
git clone -q --depth 1 --branch "$TAG" "https://github.com/$UPSTREAM_REPO" "$ZY"
sh "$HERE/scripts/apply-port.sh" "$ZY" "$VERSION" "$REPO"

# The libretro cores ZyperOS ships, from its own cores release, each pinned
# by its sha256 (mk/fetch-vendor.sh)
( cd "$ZY" && ./mk/fetch-vendor.sh )

# ...and the cores ZyperOS builds itself (its mk/build-*.sh), which its own
# releases carry from the builder's vendor/ and no download has
sh "$HERE/scripts/vendor-cores.sh" "$ZY"

# The kernel with the port's fragment, before hours of Buildroot: stop here
# if a line of it does not hold on this ZyperOS's kernel config. Buildroot's
# own merge says nothing about a line that did not take.
sh "$HERE/scripts/kernel-fragment-check.sh" "$ZY"

make -C "$ZY/plastron" x35s
cp "$ZY/plastron/out/x35s-sdcard.img" "$OUT/x35s-sdcard.img"

# The release's files, packed where the build's output is (the Docker volume)
docker run --rm --user root -e VERSION="$VERSION" -e UPVER="$UPVER" \
	-v "$ZY/plastron:/src:ro" -v "$ZY:/zyperos:ro" -v plastron-work:/work \
	-v "$HERE/scripts:/port-scripts:ro" -v "$OUT:/out" plastron-builder \
	sh /port-scripts/pack-release.sh
docker run --rm --user root -v "$OUT:/out" plastron-builder chown -R "$(id -u):$(id -g)" /out
rm -f "$OUT/x35s-sdcard.img"

# System Update's two lists, signed outside the container
cd "$OUT"
if [ -n "${UPDATE_SIGNING_KEY_FILE:-}" ] && [ -s "$UPDATE_SIGNING_KEY_FILE" ]; then
	for kind in update system; do
		ZYPEROS_UPDATE_KEYS=$HERE/keys sh "$ZY/tools/update-key.sh" sign \
			"ZyperOS-x35s-$kind.txt.unsigned" "ZyperOS-x35s-$kind.txt" "$UPDATE_SIGNING_KEY_FILE"
	done
else
	echo "build: no signing key (UPDATE_SIGNING_KEY_FILE): the image is built, with no update files." >&2
	echo "build: a handheld on this release cannot update itself to it; write the card instead." >&2
	rm -f ./*-update.zpk ./*-system.zpk
fi
rm -f ./*.unsigned
shasum -a 256 ZyperOS-* > SHA256SUMS
printf '%s\n' "$VERSION" > VERSION.txt
printf '%s\n' "$TAG" > UPSTREAM.txt
ls -l
