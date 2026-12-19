/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef ZYPEROS_X35S_LEVELS_H
#define ZYPEROS_X35S_LEVELS_H

/* The Powkiddy X35S's levels: the windows of the RK817's "Master Playback
 * Volume" and the backlight's rungs. Its speakers play from the headphone
 * output through an amplifier (the device tree's spk_amp), so both windows
 * are the headphone path's. The numbers are the BatleXP G350's
 * (src/device/g350_levels.h), a start: set by ear on an X35S, a game
 * playing, they change here and in diatom/port/x35s.c. The backlight is
 * linear 0..255 in its tree (board/x35s/dts), as the ladder expects. */
#define SPK_ATT_TOP    7
#define SPK_ATT_BOTTOM 188
#define HP_ATT_TOP     7
#define HP_ATT_BOTTOM  188

#include "rk817_levels.h"

static const unsigned char bright_ladder[] __attribute__((unused)) = {
	9, 13, 17, 23, 31, 42, 57, 77, 103, 140, 189, 255
};
#define BRIGHT_MAX ((int)(sizeof bright_ladder / sizeof bright_ladder[0]) - 1)

#endif
