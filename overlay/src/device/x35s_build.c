/* SPDX-License-Identifier: GPL-3.0-only */
/* The Powkiddy X35S's build and card (src/device/build.h): an RK3566, four
 * Cortex-A55 on the aarch64 devices' A53 baseline (the cores ZyperOS fetches
 * are built for it), its platform layer and Diatom port the Pixel 2's with
 * its own switches (src/device/x35s.c, diatom/port/x35s.c), and the Pixel
 * 2's card layout: MBR, X35SBOOT at 1, root A at 2, games at 3, root B at 4
 * (plastron's board/x35s/genimage.cfg and board/zyperos/post-image-slots.sh).
 *
 * Its helpers: System Update, PortMaster's ports with portkeys over them
 * (its hardware tools/pkdev_x35s.c) and Home (tools/zyhome.c). NES Player 2
 * and your PICO-8's Shader and Border are left for when it has been tried.
 *
 * A port kept outside ZyperOS's repository (zyperos-x35s). Untried. */
#include "build.h"

const dev_build device_build_x35s = {
	.id = "x35s",
	.arch = "aarch64",
	.mcpu = "cortex-a53",
	.cpu = "cortex-a55",
	.backend = "x35s",
	.diatom_port = "x35s",
	.table = "mbr",
	.part_boot = 1,
	.part_root_a = 2,
	.part_root_b = 4,
	.part_games = 3,
	.helpers = DEV_HELPER_PORTKEYS | DEV_HELPER_ZYHOME | DEV_HELPER_UPDATE | DEV_HELPER_PORTS,
	/* Its 640x480 panel as it scans: the Shader list's pictures for it */
	.shaderdemo = "640x480",
};
