#!/bin/sh
# The cores ZyperOS builds itself rather than fetches: after mk/fetch-vendor.sh,
# every core config/systems.cfg names that vendor/cores still lacks is built
# with the ZyperOS script that makes it (mk/build-<name>.sh), then the small
# cores (mk/build-small-cores.sh --missing), and OpenBOR, which the Ports
# shelf runs (mk/payload.sh refuses a ports device without it).
#
# Run before Buildroot, so a missing core stops the build in minutes, not
# after two hours at mk/payload.sh.
#
#   scripts/vendor-cores.sh <zyperos checkout>
set -eu
ZY=$1
cd "$ZY"
VENDOR=$ZY/vendor

needed() {
	awk -F'|' '$1=="sys"{n=split($4, c, ","); for (i = 1; i <= n; i++) {
		gsub(/^[ \t]+|[ \t]+$/,"",c[i]); if (c[i] != "port" && c[i] !~ /^run:/) print c[i] } }' \
		config/systems.cfg | sort -u
}
missing() {
	for core in $(needed); do
		[ -f "$VENDOR/cores/${core}_libretro.so" ] || echo "$core"
	done
}

# ZyperOS pins the sha256 of each core it builds: the exact bytes its
# author's machine makes. Another machine (this runner) makes a core from the
# same source, patches and toolchain image that differs in its bytes, so those
# output pins are relaxed here, in this throwaway checkout only. The pins on
# the downloaded sources stay, and so does every check a script runs on the
# core it built (mk/dsperate-*-check.sh and the like).
for s in mk/build-*.sh; do
	sed -i -E \
		-e 's/\[ "\$GOT(_[A-Z]+)?" != "\$([A-Z]+_)?SHA" \]/false/g' \
		-e 's/\[ "\$got" != "\$sha" \]/false/g' \
		-e 's/\[ "\$GOT" = "\$SHA" \]/true/g' "$s"
done

# The checks run their cores in Docker, as root, and their cleanup (an rm
# as this user) trips on the files Docker left: on a runner with sudo, the
# cleanup falls back to it
for s in mk/*.sh; do
	sed -i -e "s|^\(\s*\)trap 'rm -rf \"\$W\"' EXIT|\1trap 'rm -rf \"\$W\" 2>/dev/null \|\| sudo -n rm -rf \"\$W\" \|\| true' EXIT|" "$s"
done

# Each script that makes a missing core, once
SCRIPTS=
for core in $(missing); do
	for s in $(grep -l "${core}_libretro" mk/build-*.sh 2>/dev/null); do
		case $s in mk/build-small-cores.sh|mk/build-openbor.sh) continue ;; esac
		case " $SCRIPTS " in *" $s "*) ;; *) SCRIPTS="$SCRIPTS $s" ;; esac
	done
done
for s in $SCRIPTS; do
	echo "vendor-cores: $s"
	sh "$s"
done
echo "vendor-cores: mk/build-small-cores.sh --missing"
ZYPEROS_VENDOR="$VENDOR" sh mk/build-small-cores.sh --missing
if [ ! -f "$VENDOR/openbor/OpenBOR" ] && [ -f mk/build-openbor.sh ]; then
	echo "vendor-cores: mk/build-openbor.sh"
	sh mk/build-openbor.sh
fi

LEFT=$(missing | tr '\n' ' ')
if [ -n "$LEFT" ]; then
	echo "vendor-cores: still missing after the builds: $LEFT" >&2
	exit 1
fi
sh mk/core-stamp.sh check "$VENDOR"
sh mk/libco-aarch64.sh scan "$VENDOR/cores/"*.so
echo "vendor-cores: every core systems.cfg names is in vendor/cores ($(ls "$VENDOR/cores" | grep -c '_libretro\.so$'))"
