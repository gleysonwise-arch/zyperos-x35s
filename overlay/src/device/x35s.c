/* SPDX-License-Identifier: GPL-3.0-only */
/* The Powkiddy X35S: the GKD Pixel 2's device file (src/device/pixel2.c),
 * whose RK817 (sound, battery, charger, power key), Panfrost, KMS display
 * and evdev input it shares on another chip, the RK3566, with what tells
 * the two apart:
 *
 * - its folder on the card, .userdata/x35s;
 * - its keys and two sticks, its profile's table (src/device/x35s_input.h);
 * - the headphone jack read (RK_JACK 1): gpio4 PC6, the sound card's
 *   hp-det (rk3566-powkiddy-x55.dts);
 * - it charges through the RK817's own input, as the Pixel 2 (no
 *   RK_DC_ONLINE);
 * - its levels (RK_LEVELS_H, src/device/x35s_levels.h).
 *
 * What the Pixel 2's file reads of the RK3326 alone (the PX30's saturation
 * knob, its DDR's devfreq, its USB role switch) is not there on an RK3566
 * and each is read as missing. Untried on an X35S. */
#define RK_ID            "x35s"
#define RK_LEVELS_H      "x35s_levels.h"
#define RK_JACK          1

#include "pixel2.c"
