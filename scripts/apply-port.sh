#!/bin/sh
# Put the X35S port into a ZyperOS checkout.
#
#   scripts/apply-port.sh <zyperos checkout> <version> [<owner/repo>]
#
# <version> is what the build calls itself (scripts/versions.sh: 1.1.200 for
# ZyperOS 1.1.2, 1.1.201 for a fix of the port). <owner/repo> is the GitHub repository whose releases the
# handheld's System Update reads (this port's own); left out, System Update
# keeps ZyperOS's address, where there is no X35S release, so it finds none.
#
# Everything is added, nothing of ZyperOS's is rewritten, but five small
# things that have no other way in (and a line added to NOTICE saying the
# copy is modified): one line in config/handhelds, the
# version line of the Makefile, a target at the end of plastron/Makefile, the
# update's two addresses in update/main.c, and the port's public key beside
# ZyperOS's in res/update/keys. Each is checked: if ZyperOS changes the line
# this script expects, it stops and says which, and nothing is built blind.
set -eu
HERE=$(cd "$(dirname "$0")/.." && pwd)
ZY=${1:?usage: apply-port.sh <zyperos checkout> <version> [<owner/repo>]}
VERSION=${2:?usage: apply-port.sh <zyperos checkout> <version> [<owner/repo>]}
REPO=${3:-}
ZY=$(cd "$ZY" && pwd)

die() { echo "apply-port: $*" >&2; exit 1; }

[ -f "$ZY/config/handhelds" ] && [ -f "$ZY/plastron/Makefile" ] && [ -f "$ZY/src/device/pixel2.c" ] ||
	die "$ZY is not a ZyperOS checkout"
printf '%s\n' "$VERSION" | grep -Eq '^[0-9]+\.[0-9]+\.[0-9]+$' ||
	die "version $VERSION is not three plain numbers (a.b.c): ZyperOS's tools take nothing else, and a suffix is a test build"

# 1. The port's own files, every one new to the tree
( cd "$HERE/overlay" && find . -type f ) | while read -r f; do
	f=${f#./}
	if [ -e "$ZY/$f" ] && ! cmp -s "$HERE/overlay/$f" "$ZY/$f"; then
		echo "apply-port: $f is in ZyperOS already and differs: ZyperOS may have an X35S port of its own now" >&2
		exit 1
	fi
done
cp -a "$HERE/overlay/." "$ZY/"
echo "apply-port: the port's files are in"

# 2. Its Buildroot config, from the G350's as ZyperOS has it now
python3 "$HERE/scripts/make-defconfig.py" "$ZY"

# 3. The list of handhelds
if ! grep -qx 'x35s' "$ZY/config/handhelds"; then
	grep -qx 'g350' "$ZY/config/handhelds" || die "config/handhelds has no g350 line: its format changed"
	printf 'x35s\n' >> "$ZY/config/handhelds"
fi

# 4. The version
n=$(grep -c '^VERSION ?= ' "$ZY/Makefile" || true)
[ "$n" = 1 ] || die "the Makefile has $n 'VERSION ?= ' lines, not one"
sed -i "s/^VERSION ?= .*/VERSION ?= $VERSION/" "$ZY/Makefile"

# 5. plastron's target
if ! grep -q '^x35s:' "$ZY/plastron/Makefile"; then
	grep -q '^g350: builder volume cores$' "$ZY/plastron/Makefile" ||
		die "plastron/Makefile's g350 target changed: look at it and at the target below"
	grep -q '^copy-out:' "$ZY/plastron/Makefile" || die "plastron/Makefile has no copy-out target"
	cat >> "$ZY/plastron/Makefile" <<'MK'

# ZyperOS on the Powkiddy X35S (zyperos-x35s, a port kept outside this
# repository): the Pixel 2's system on an RK3566 (FLAVOR=x35s,
# configs/x35s_defconfig), in output-x35s, out/x35s-sdcard.img.
.PHONY: x35s
x35s: builder volume cores
	docker run --rm -t --init $(STAMP) -v $(CURDIR):/src:ro $(SOURCES) \
		-v $(VOLUME):/work $(IMAGE) env FLAVOR=x35s sh /src/scripts/build.sh $(X35S_TARGET)
	$(if $(X35S_TARGET),,$(MAKE) copy-out OUTPUT=output-x35s CARD=x35s-sdcard.img)
MK
fi

# 6. System Update: the port's releases and the port's key
KEYS=$(ls "$HERE"/keys/*.pem 2>/dev/null || true)
if [ -n "$REPO" ]; then
	case $REPO in */*) ;; *) die "$REPO is not owner/repo" ;; esac
	f=$ZY/update/main.c
	a=$(grep -c '^#define DEFAULT_SOURCE "https://github.com/tarikbc/ZyperOS/releases/latest/download/"$' "$f" || true)
	b=$(grep -c '^#define DEFAULT_RELEASES "https://api.github.com/repos/tarikbc/ZyperOS/releases?per_page=30"$' "$f" || true)
	[ "$a" = 1 ] && [ "$b" = 1 ] || die "update/main.c's DEFAULT_SOURCE or DEFAULT_RELEASES changed ($a, $b)"
	sed -i -e "s|^#define DEFAULT_SOURCE .*|#define DEFAULT_SOURCE \"https://github.com/$REPO/releases/latest/download/\"|" \
		-e "s|^#define DEFAULT_RELEASES .*|#define DEFAULT_RELEASES \"https://api.github.com/repos/$REPO/releases?per_page=30\"|" "$f"
	echo "apply-port: System Update reads github.com/$REPO's releases"
fi
if [ -n "$KEYS" ]; then
	[ -d "$ZY/res/update/keys" ] || die "no res/update/keys in ZyperOS"
	cp $KEYS "$ZY/res/update/keys/"
	echo "apply-port: the image trusts $(ls "$HERE"/keys/*.pem | xargs -n1 basename | tr '\n' ' ')"
else
	echo "apply-port: no key in keys/: this image's System Update will take no update (scripts/new-key.sh)"
fi

# 7. NOTICE: the modification statement ZyperOS's TRADEMARK.md and GPL-3.0
# section 5(a) ask of a changed copy, below the author's own lines
if [ -f "$ZY/NOTICE" ] && ! grep -q 'Powkiddy X35S port' "$ZY/NOTICE"; then
	printf '\nModified: Powkiddy X35S port (unofficial, not made or supported by the author of\nZyperOS) added %s%s.\n' \
		"$(date -u +%Y-%m-%d)" "${REPO:+, from https://github.com/$REPO}" >> "$ZY/NOTICE"
fi

# 8. The generated lists (src/device/handhelds.h, config/device/x35s.*)
make -C "$ZY" --no-print-directory device-files > /dev/null
[ -f "$ZY/config/device/x35s.mk" ] || die "make device-files wrote no config/device/x35s.mk"
echo "apply-port: done, ZyperOS $VERSION with the X35S"
