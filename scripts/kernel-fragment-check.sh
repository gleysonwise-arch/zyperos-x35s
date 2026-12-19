#!/bin/sh
# Every line of the X35S's kernel fragment names an option. Buildroot merges
# the fragment without a word about a line that did not take (an option
# renamed or gone in a newer kernel), and the card would then start without,
# say, its display controller. This looks the names up in the kernel config
# ZyperOS builds from and in the fragment, and fails on a line that is not
# "CONFIG_X=y" or that the base config explicitly turns into something this
# cannot check. The real proof is the kernel's own .config after the build
# (scripts/build.sh prints the lines that did not hold from it, where it can).
#
#   scripts/kernel-fragment-check.sh <zyperos checkout>
set -eu
ZY=${1:?usage: kernel-fragment-check.sh <zyperos checkout>}
F=$ZY/plastron/buildroot/board/x35s/linux-x35s.fragment
BASE=$ZY/plastron/buildroot/board/px2/linux.config
[ -f "$F" ] && [ -f "$BASE" ] || { echo "kernel-fragment-check: no fragment or no base config" >&2; exit 1; }
bad=0
while IFS= read -r line; do
	case $line in ''|'#'*) continue ;; esac
	case $line in
	CONFIG_[A-Z0-9_]*=y) ;;
	*) echo "kernel-fragment-check: not an option line: $line" >&2; bad=1 ;;
	esac
done < "$F"
# What the port leans on from the base config: gone from it, the port's
# assumptions are gone too
for need in CONFIG_DRM_ROCKCHIP=y CONFIG_ROCKCHIP_DW_MIPI_DSI=y CONFIG_DRM_PANFROST=y CONFIG_MFD_RK8XX_I2C=y \
	CONFIG_ROCKCHIP_SARADC=y CONFIG_PHY_ROCKCHIP_INNO_USB2=y CONFIG_PHY_ROCKCHIP_INNO_DSIDPHY=y \
	CONFIG_PWM_ROCKCHIP=y CONFIG_BACKLIGHT_PWM=y CONFIG_DW_WATCHDOG=y CONFIG_SQUASHFS=y \
	CONFIG_COMMON_CLK_SCMI=y CONFIG_ARM_SCMI_TRANSPORT_SMC=y CONFIG_CPUFREQ_DT=y CONFIG_LEDS_GPIO=y \
	CONFIG_KEYBOARD_GPIO=y CONFIG_MMC_DW_ROCKCHIP=y CONFIG_ROCKCHIP_PM_DOMAINS=y CONFIG_ROCKCHIP_IODOMAIN=y; do
	grep -qx "$need" "$BASE" || { echo "kernel-fragment-check: $BASE no longer has $need, which the X35S needs: add it to the fragment" >&2; bad=1; }
done
[ "$bad" = 0 ] || exit 1
echo "kernel-fragment-check: the fragment's lines are options, and the base config has what the port leans on"
