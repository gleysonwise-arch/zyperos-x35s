# The X35S's boot loader

`u-boot-x35s.bin` is mainline U-Boot 2026.01 for the RK3566, as ROCKNIX builds
it for the handhelds whose device tree the card names (its `u-boot-Specific`
package: `quartz64-a-rk3566_defconfig` with two small patches, TF-A's BL31 for
the RK3568 and Rockchip's DDR blob `rk3568_ddr_1560MHz_v1.26.bin` as TPL).
The file is the one `gleysonwise-arch/darkos_x35-by-AveyondFly` ships as
`RK3566-Specific_uboot.bin` and writes at sector 64 of its dArkOS card for the
X35S, so it is known to start this handheld. It goes at 32 KiB of the card
(`genimage.cfg`), the same place.

It is taken as a binary, not built here, because a boot loader that does not
start leaves a black screen and nothing to read, and this one is known to
start the X35S. Its source:

- U-Boot: https://github.com/u-boot/u-boot, tag `v2026.01` (GPL-2.0+)
- ROCKNIX's recipe and patches: https://github.com/ROCKNIX/distribution,
  `projects/ROCKNIX/devices/RK3566/packages/u-boot-Specific/`
- TF-A: https://github.com/ARM-software/arm-trusted-firmware (BSD-3-Clause)
- The DDR blob: https://github.com/rockchip-linux/rkbin (Rockchip's license,
  redistributable)

What it has that the boot script needs: `load`, `env import/export`,
`fatwrite`, `itest`, `fdt apply`, `booti`, and standard boot, which finds
`boot.scr` on the card's first FAT partition. It has no `setexpr`, which
ZyperOS's shared `bootstate.cmd` uses twice; `post-image.sh` writes those two
lines another way for this board.
