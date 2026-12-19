#!/bin/sh
# Assemble the X35S's card image: the Pixel 2's way (board/px2/post-image.sh)
# through the shared board/zyperos/post-image-slots.sh, with the X35S's boot
# loader and boot partition.
#
# The X35S's U-Boot has no setexpr (bootloader/README.md), which the shared
# bootstate.cmd uses in two lines: where it reads bootstate.txt (the prelude
# sets zy_state itself) and the count of a trial's starts, written here as a
# chain of tests. The shared scripts are run from a copy with those two lines
# changed; a bootstate.cmd that no longer has exactly those two stops the
# build, so a change upstream is seen and not booted blind.
set -eu
BOARD_DIR=$(dirname "$0")
COMMON=$BR2_EXTERNAL_PX2_PATH/board/zyperos

cp "$BOARD_DIR/bootloader/u-boot-x35s.bin" "$BINARIES_DIR/"
cp "$BOARD_DIR/x35s-boot.txt" "$BINARIES_DIR/"

n=$(grep -c '^[[:space:]]*setexpr ' "$COMMON/bootstate.cmd" || true)
a=$(grep -c '^setexpr zy_state ${scriptaddr} + 0x100000$' "$COMMON/bootstate.cmd" || true)
b=$(grep -c '^[[:space:]]*setexpr try ${try} + 1$' "$COMMON/bootstate.cmd" || true)
if [ "$n" != 2 ] || [ "$a" != 1 ] || [ "$b" != 1 ]; then
	echo "x35s post-image: board/zyperos/bootstate.cmd's setexpr lines changed ($n, $a, $b):" \
		"the X35S's U-Boot has no setexpr, so this script must write them another way" >&2
	exit 1
fi
WORK=$BINARIES_DIR/x35s-slots
rm -rf "$WORK"
mkdir -p "$WORK"
cp "$COMMON"/* "$WORK/" 2>/dev/null || true
sed -e '/^setexpr zy_state ${scriptaddr} + 0x100000$/d' \
	-e 's/^\([[:space:]]*\)setexpr try ${try} + 1$/\1if test "${try}" = "0"; then setenv try 1; elif test "${try}" = "1"; then setenv try 2; else setenv try 3; fi/' \
	"$COMMON/bootstate.cmd" > "$WORK/bootstate.cmd"
if grep -q setexpr "$WORK/bootstate.cmd" "$BOARD_DIR/boot-prelude.cmd" "$COMMON/boot-slots.cmd"; then
	echo "x35s post-image: a setexpr is left in the boot script" >&2
	exit 1
fi
sh "$WORK/post-image-slots.sh" "$BOARD_DIR" "$COMMON/boot-slots.cmd"
rm -rf "$WORK"
