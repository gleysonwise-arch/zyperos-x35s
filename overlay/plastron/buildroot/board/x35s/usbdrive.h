/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The Powkiddy X35S's facts for plastron's usbdrive (package/usbdrive/src/
 * device.h includes this file alone; usbdrive.mk names it for ZYDEV_ID x35s).
 *
 * Its games partition is the card's third (datapart, as on the Pixel 2), the
 * card mmcblk0 by its device tree's aliases, and its gadget the Pixel 2's px2
 * (board/px2's S40usbgadget runs on this image too). Its panel scans 640x480
 * landscape. Its pad sends BTN_EAST for the A cap and BTN_SOUTH for the B
 * cap; it has no MENU key, so R3 stands in, the launcher's first choice for MENU there (src/device/x35s_input.h).
 * Untried on an X35S.
 */
#define DEV_PART       "/dev/mmcblk0p3"
#define DEV_PART_STAT  "/sys/class/block/mmcblk0p3/stat"
#define DEV_GADGET     "/sys/kernel/config/usb_gadget/px2"
#define DEV_VBUS_IN    "/sys/class/power_supply/rk817-charger/online"
#define DEV_TURNED     false
#define DEV_KEY_A      BTN_EAST
#define DEV_KEY_B      BTN_SOUTH
#define DEV_KEY_FN     BTN_THUMBR
