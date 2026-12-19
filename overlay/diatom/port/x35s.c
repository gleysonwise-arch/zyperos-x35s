/* SPDX-License-Identifier: MPL-2.0 */
/* Powkiddy X35S port: the GKD Pixel 2's (port/pixel2.c), whose Panfrost, KMS
 * flip thread, RK817 sound and levels it shares on another chip, the RK3566,
 * with the X35S's keys and two sticks as its device tree sends them
 * (ZyperOS's src/device/x35s_input.h) and its folder on the card. Its panel
 * scans 640x480 landscape, so pixel2.c's turn is none.
 *
 * Its clocks are the RK3566's (rk356x-base.dtsi and rk3566.dtsi's tables):
 * the CPU's steps 408, 600, 816, 1104, 1416, 1608 and 1800 MHz, Medium
 * 1416 and Light 1104; the GPU, fde60000.gpu, 200 to 800 MHz, Medium 600
 * and Light 400, its floor for Fast Forward 800. It has no DDR devfreq
 * (RK_DMC 0). The jack is read (RK_JACK 1). Untried on an X35S. */
#define RK_PORT          "x35s"
#include "../../src/device/x35s_input.h"
#define RK_KEYS          X35S_KEYS
#define RK_STICKS        1
#define RK_STICK_DEAD    X35S_STICK_DEAD
#define RK_DMC           0
#define RK_JACK          1
/* Match src/device/x35s_levels.h: change one, change the other */
#define RK_LEVELS        1
#define SPK_ATT_TOP      7
#define SPK_ATT_BOTTOM   188
#define HP_ATT_TOP       7
#define HP_ATT_BOTTOM    188
#define RK_GPU_NODE      "fde60000.gpu"
#define RK_GPU_LIGHT     400000000
#define RK_GPU_MEDIUM    600000000
#define RK_GPU_TOP       800000000
#define RK_POWER { \
	.clock = { \
		{ DIATOM_CPUFREQ "scaling_max_freq", { NULL, "1416000", "1104000" }, \
		  DIATOM_CPUFREQ "cpuinfo_max_freq" }, \
		{ "/sys/class/devfreq/" RK_GPU_NODE "/max_freq", \
		  { "0", "600000000", "400000000" }, NULL }, \
	}, \
	.n = 2, \
	.gpu_floor = "/sys/class/devfreq/" RK_GPU_NODE "/min_freq", \
	.gpu_floor_top = "800000000", \
}

#include "pixel2.c"
