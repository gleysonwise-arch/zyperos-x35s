/* SPDX-License-Identifier: GPL-3.0-only */
/* The Powkiddy X35S's core options (src/device/profile.h, coreopts), given at
 * a game's start where the player has set none. None is measured on an X35S:
 * they are the BatleXP G350's (src/device/g350_coreopts.c), the careful
 * choices of a slower chip, without its rumble (no motor known on the X35S).
 * Its RK3566 has room for more (a Mali-G52 under Panfrost); raise them here
 * as each is tried. */
#include "profile.h"

const dev_default dev_coreopts_x35s[] = {
	/* flycast2021, the Dreamcast's, at 320x240 */
	{ "coreopt..reicast_internal_resolution", "320x240" },
	/* Mupen64Plus-Next, the Nintendo 64's second core: GLideN64 at 320x240,
	 * no framebuffer emulation (Panfrost) */
	{ "coreopt..mupen64plus-43screensize", "320x240" },
	{ "coreopt.N64.mupen64plus-EnableFBEmulation", "False" },
	/* ParallelN64, the Nintendo 64's default */
	{ "coreopt.N64.parallel-n64-gfxplugin", "glide64" },
	{ "coreopt.N64.parallel-n64-gfxplugin-accuracy", "medium" },
	{ "coreopt.N64.parallel-n64-framerate", "fullspeed" },
	{ "coreopt.N64.parallel-n64-rspplugin", "hle" },
	{ "coreopt.N64.parallel-n64-cpucore", "dynamic_recompiler" },
	{ "coreopt.N64.parallel-n64-screensize", "320x240" },
	/* The PlayStation's DualShock turns analog on L3+R3, the two sticks'
	 * clicks together, which a game's own buttons do not press as they
	 * can L1+R1+SELECT, the core's default */
	{ "coreopt.PS1.pcsx_rearmed_analog_combo", "l3+r3" },
	/* Opera, the 3DO's: its DSP on a thread of its own */
	{ "coreopt..opera_dsp_threaded", "enabled" },
	/* PPSSPP, the PSP's, as on the Pixel 2 */
	{ "coreopt.PSP.ppsspp_backend",                       "opengl" },
	{ "coreopt.PSP.ppsspp_cpu_core",                      "JIT" },
	{ "coreopt.PSP.ppsspp_fast_memory",                   "enabled" },
	{ "coreopt.PSP.ppsspp_internal_resolution",           "480x272" },
	{ "coreopt.PSP.ppsspp_auto_frameskip",                "disabled" },
	{ "coreopt.PSP.ppsspp_frameskip",                     "disabled" },
	{ "coreopt.PSP.ppsspp_frame_duplication",             "disabled" },
	{ "coreopt.PSP.ppsspp_gpu_hardware_transform",        "enabled" },
	{ "coreopt.PSP.ppsspp_software_skinning",             "enabled" },
	{ "coreopt.PSP.ppsspp_lazy_texture_caching",          "enabled" },
	{ "coreopt.PSP.ppsspp_spline_quality",                "Low" },
	{ "coreopt.PSP.ppsspp_skip_gpu_readbacks",            "enabled" },
	{ "coreopt.PSP.ppsspp_texture_anisotropic_filtering", "disabled" },
	{ "coreopt.PSP.ppsspp_texture_scaling_level",         "disabled" },
	{ NULL, NULL },
};
