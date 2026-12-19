#!/bin/sh
# Inside plastron's builder container: the X35S's release files from the
# build's output, as plastron's scripts/release.sh makes them for ZyperOS's
# own handhelds (the image, System Update's folder pack and system pack with
# their lists, unsigned). /src is plastron, /zyperos is ZyperOS with the port
# in, /work the build's volume, /out where the files go.
set -eu
DEVICE=x35s
OUTPUT=/work/output-$DEVICE
NAME=ZyperOS-v$VERSION-$DEVICE
[ -f "$OUTPUT/images/sdcard.img" ] || { echo "pack-release: no $OUTPUT/images/sdcard.img" >&2; exit 1; }

# A key of someone's on the image is no release
if [ -e "$OUTPUT/target/root/.ssh" ]; then
	echo "pack-release: $OUTPUT/target/root/.ssh is in the image" >&2
	exit 1
fi

rm -f /out/ZyperOS-*
xz -T0 -6 -c "$OUTPUT/images/sdcard.img" > "/out/$NAME.img.xz"

# What's New on the handheld: ZyperOS's own notes for the version built
NOTES=/zyperos/docs/releases/v$UPVER.md
[ -f "$NOTES" ] && NOTES_ARG="--notes $NOTES" || NOTES_ARG=

CARDDIR=$OUTPUT/target/usr/share/zyperos/card
if [ ! -f "$CARDDIR/ZyperOS/zyperos-update" ]; then
	echo "pack-release: the card's folder has no zyperos-update: no System Update on this image" >&2
	exit 1
fi
python3 /zyperos/tools/update-pack.py --payload "$CARDDIR/ZyperOS" --card-extra "$CARDDIR" \
	--version "$VERSION" --device "$DEVICE" --out /out $NOTES_ARG

SYS=/tmp/release-system-$DEVICE
rm -rf "$SYS"
mkdir -p "$SYS/boot"
cp "$OUTPUT/images/rootfs.squashfs" "$SYS/root.squashfs"
cp "$OUTPUT/images/Image" "$SYS/boot/"
for dtb in "$OUTPUT/images/"*.dtb; do cp "$dtb" "$SYS/boot/"; done
python3 /zyperos/tools/update-pack.py --kind system --payload "$SYS" \
	--version "$VERSION" --device "$DEVICE" --out /out $NOTES_ARG
ls -l /out
