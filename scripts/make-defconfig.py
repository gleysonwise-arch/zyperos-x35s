#!/usr/bin/env python3
"""Write plastron's x35s_defconfig from ZyperOS's own g350_defconfig.

The X35S's system is the BatleXP G350's (the GKD Pixel 2's system as a
standalone board) with another CPU, kernel fragment, device tree, pad driver
and boot loader. Deriving it at each build keeps it in step with ZyperOS:
a package or a kernel version ZyperOS changes for the G350 changes here too.
Every line this script expects must be there, or it stops: a change upstream
is then looked at, never built blind.

usage: make-defconfig.py <zyperos checkout>
"""
import re
import sys
from pathlib import Path

root = Path(sys.argv[1])
src = root / "plastron/buildroot/configs/g350_defconfig"
dst = root / "plastron/buildroot/configs/x35s_defconfig"
s = src.read_text()

def must(old, new):
    global s
    if s.count(old) != 1:
        sys.exit(f"make-defconfig: expected exactly one {old!r} in {src} (found {s.count(old)})")
    s = s.replace(old, new)

s = s[s.index("BR2_PLASTRON_DEVICE"):]
must('BR2_PLASTRON_DEVICE="g350"', 'BR2_PLASTRON_DEVICE="x35s"')
must("BR2_cortex_a35=y", "BR2_cortex_a55=y")
must('BR2_TARGET_GENERIC_HOSTNAME="g350"', 'BR2_TARGET_GENERIC_HOSTNAME="x35s"')
must('BR2_TARGET_GENERIC_ISSUE="g350"', 'BR2_TARGET_GENERIC_ISSUE="x35s"')
must("board/g350/post-image.sh", "board/x35s/post-image.sh")
must("board/g350/linux-g350.fragment", "board/x35s/linux-x35s.fragment")
must('BR2_LINUX_KERNEL_PATCH="$(BR2_EXTERNAL_PX2_PATH)/board/px2/patches/linux"',
     'BR2_LINUX_KERNEL_PATCH="$(BR2_EXTERNAL_PX2_PATH)/board/px2/patches/linux '
     '$(BR2_EXTERNAL_PX2_PATH)/board/x35s/patches/linux"')
m = re.findall(r'^BR2_LINUX_KERNEL_INTREE_DTS_NAME="[^"]*"\n', s, flags=re.M)
if len(m) != 1:
    sys.exit(f"make-defconfig: expected one BR2_LINUX_KERNEL_INTREE_DTS_NAME line in {src}")
# The X35S's tree is out of the kernel's: Buildroot copies it into
# arch/arm64/boot/dts/ and builds it (board/x35s/dts)
s = s.replace(m[0], 'BR2_LINUX_KERNEL_CUSTOM_DTS_PATH="$(BR2_EXTERNAL_PX2_PATH)/board/x35s/dts/'
                    'rk3566-powkiddy-x35s-zyperos.dts $(BR2_EXTERNAL_PX2_PATH)/board/x35s/dts/'
                    'rk3566-powkiddy-x35s-zyperos-hdmi.dts"\n')
for needed in ("BR2_LINUX_KERNEL_USE_CUSTOM_CONFIG=y", "board/px2/linux.config",
               "BR2_LINUX_KERNEL_DTS_SUPPORT=y", "BR2_PACKAGE_MESA3D_PX2=y",
               "BR2_TARGET_ROOTFS_SQUASHFS=y", "BR2_PACKAGE_HWDOG=y"):
    if needed not in s:
        sys.exit(f"make-defconfig: {src} no longer has {needed}")
# The comments that name the G350 would mislead here
s = "\n".join(l for l in s.split("\n") if not (l.startswith("#") and re.search(r"g350", l, re.I)))
head = """# Powkiddy X35S (Rockchip RK3566): written by zyperos-x35s's
# scripts/make-defconfig.py from g350_defconfig at each build. Do not edit.
# The GKD Pixel 2's system as the BatleXP G350's config has it, with an
# RK3566 kernel fragment (board/x35s/linux-x35s.fragment), the X35S's pad
# driver (board/x35s/patches/linux), device tree (board/x35s/dts) and boot
# loader (board/x35s/bootloader). ZyperOS goes on top: board/zyperos/
# zyperos.config and board/x35s/x35s.config (FLAVOR=x35s).
"""
dst.write_text(head + s)
print(f"make-defconfig: wrote {dst}")
