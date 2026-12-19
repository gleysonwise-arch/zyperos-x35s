#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# The Powkiddy X35S's part of ZyperOS's card script: sourced by launch.sh
# (sd/zyperos/launch.sh) before anything else, never run. mk/payload.sh puts
# it beside launch.sh as ZyperOS/device.sh.
#
# The GKD Pixel 2's system on an RK3566 (a port kept outside ZyperOS's
# repository, zyperos-x35s). It has no radio of its own; a USB Wi-Fi adapter
# on a USB port is followed as on the Pixel 2 and the R36S. Untried.

export USERDATA_PATH=$SDCARD/.userdata/x35s

# What it has of launch.sh's features (launch.sh lists them all)
HAS_PORTS=1        # bash and the rest in its image (plastron's board/zyperos/ports.config)
HAS_PORTMASTER=1   # its files in this payload (ZyperOS/portmaster, src/device/x35s_build.c)
HAS_PORTKEYS=1     # portkeys in this payload: its MENU from its profile, tools/pkdev_x35s.c
HAS_PORT_STILL=1   # the loading screen held by plastron's splash, at the panel's own 640x480
HAS_PORT_TURN=0    # its panel is landscape (640x480), not turned
HAS_ZYHOME=1       # MENU+START held: zyhome reads its pad from src/device/x35s_input.h
HAS_USBDRIVE=1     # plastron's usbdrive with board/x35s/usbdrive.h
HAS_OFF_PENDING=1  # its power-off has the Pixel 2's last step (plastron's lastoff)
# retrogame_joypad as SDL knows it, matching src/device/x35s_input.h's
# X35S_SDL_PAD
export ZYPEROS_SDL_PAD="19009b4d4b4800000111000000010000,retrogame_joypad," ZYPEROS_SDL_PAD_CRC=4d9b \
	ZYPEROS_SDL_PAD_DPAD=12 ZYPEROS_SDL_PAD_A=1
# The equalizer over a port's sound, as on the Pixel 2 (the same RK817 dmix)
EQ_SLAVE=mixed
EQ_SLAVE_USB=usb

# The boot partition, read-only: the card's first partition, mmcblk0p1, the
# X35S's boot card being mmcblk0 (plastron's board/x35s/dts, its aliases)
device_boot_mount() {
	mkdir -p /tmp/zyperos-boot &&
		mount -t vfat -o ro,noatime,nosuid,nodev /dev/mmcblk0p1 /tmp/zyperos-boot 2> /dev/null &&
		BOOT_DIR=/tmp/zyperos-boot
}
device_boot_unmount() { umount /tmp/zyperos-boot 2> /dev/null; }

WIFI_DOWN="no adapter, or it did not come up"

# Wi-Fi follows a USB adapter as it comes and goes, as on the Pixel 2
wifi_follow() {
	i=0
	while [ $i -lt 200 ] && pidof splash > /dev/null; do
		sleep 0.1
		i=$((i + 1))
	done
	had=
	while : ; do
		if [ -d /sys/class/net/wlan0 ]; then
			if [ -z "$had" ]; then
				had=1
				boot_env
				[ "$WIFI" = 1 ] && wifi_on &
			fi
		elif [ -n "$had" ]; then
			had=
			/etc/init.d/wpa_supplicant stop > /dev/null 2>&1
		fi
		sleep 2
	done
}
device_radios() { wifi_follow; }

# What a first card's log needs to say, so a start that goes wrong can be
# read from the card on a computer (.userdata/x35s/logs): the board, the
# kernel's line, the cards, the display, the panel, the pad and its sticks,
# the sound card, the battery and charger, the GPU and the clocks. In the
# background, so nothing waits on it.
device_log() {
	{
		echo "x35s: model $(tr -d '\0' < /proc/device-tree/model 2> /dev/null)"
		echo "x35s: cmdline $(cat /proc/cmdline 2> /dev/null)"
		echo "x35s: kernel $(cat /proc/version 2> /dev/null)"
		ls /dev/mmcblk* 2> /dev/null | sed 's/^/x35s: card /'
		ls /dev/dri /dev/fb* /dev/snd 2> /dev/null | tr '\n' ' ' | sed 's/^/x35s: nodes /'
		echo
		for f in /sys/class/drm/card*-*/status; do
			[ -e "$f" ] && echo "x35s: $f $(cat "$f" 2> /dev/null) $(head -n 1 "${f%status}modes" 2> /dev/null)"
		done
		cat /proc/asound/cards 2> /dev/null | sed 's/^/x35s: sound /'
		grep -E '^(N|H|B: (KEY|ABS|SW))' /proc/bus/input/devices 2> /dev/null | sed 's/^/x35s: input /'
		for f in /sys/class/power_supply/*/uevent; do
			sed "s|^|x35s: $(basename "$(dirname "$f")") |" "$f"
		done 2> /dev/null
		for f in /sys/class/backlight/*/max_brightness /sys/class/backlight/*/brightness \
			/sys/devices/system/cpu/cpufreq/policy0/scaling_available_frequencies \
			/sys/class/devfreq/*/available_frequencies /sys/class/thermal/thermal_zone*/type \
			/sys/class/thermal/thermal_zone*/temp; do
			[ -e "$f" ] && echo "x35s: $f $(tr '\n' ' ' < "$f" 2> /dev/null)"
		done
		dmesg 2> /dev/null | grep -iE 'panel|dsi|vop|drm|panfrost|mmc[0-9]|joypad|rk817|rk808|saradc|simple-audio|asoc|i2s|dwc3|xhci|regulator|fan53555|tcs|cpufreq|watchdog|squashfs|exfat|firmware|fail|error|unable|timed out' |
			sed 's/^/kernel: /'
	} >> "$LOG" 2>&1 &
}
