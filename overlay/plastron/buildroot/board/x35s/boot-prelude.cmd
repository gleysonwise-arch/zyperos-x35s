# The Powkiddy X35S's part of boot.scr; board/zyperos/bootstate.cmd and
# boot-slots.cmd follow (board/x35s/post-image.sh). Its boot loader is
# mainline U-Boot (board/x35s/bootloader/README.md), whose standard boot runs
# this script from the card's first FAT partition and sets devtype, devnum
# and distro_bootpart for it. kernel_addr_r, fdt_addr_r and scriptaddr are
# its own (0x02000000, 0x12000000, 0x00c00000).
#
# The card the system starts from is mmcblk0 in Linux (the device tree's
# aliases, board/x35s/dts), as on the Pixel 2.
setenv zy_root /dev/mmcblk0p
setenv zy_dtb rk3566-powkiddy-x35s-zyperos.dtb
# Where bootstate.txt and the other small files are read: this U-Boot has no
# setexpr to work it out from scriptaddr (post-image.sh takes that line out)
setenv zy_state 0x00d00000
# A test card's line: the serial console on UART2 and the kernel's log on
# the screen until the boot pictures take it, a panic restarting after 10 s
setenv zy_args "rootfstype=squashfs ro rootwait console=ttyS2,1500000 console=tty1 panic=10 loglevel=7"
# The tester's own settings, KEY=VALUE lines read over the ones above
# (x35s-boot.txt says which)
setenv zy_stick_invert
setenv zy_hdmi
if load ${devtype} ${devnum}:${distro_bootpart} ${kernel_addr_r} /x35s-boot.txt; then
	env import -t ${kernel_addr_r} ${filesize}
fi
# zy_hdmi=1: the tree with the HDMI port on (board/x35s/dts), an experiment
if test "${zy_hdmi}" = "1"; then
	setenv zy_dtb rk3566-powkiddy-x35s-zyperos-hdmi.dtb
fi
if test -n "${zy_stick_invert}"; then
	setenv zy_args "${zy_args} zyperos_adc_joypad.invert=${zy_stick_invert}"
fi
