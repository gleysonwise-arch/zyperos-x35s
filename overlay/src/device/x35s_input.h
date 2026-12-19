/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef ZYPEROS_X35S_INPUT_H
#define ZYPEROS_X35S_INPUT_H

/* The Powkiddy X35S's controls as its device tree sends them (src/device/
 * devinput.h; plastron/buildroot/board/x35s/dts, "retrogame_joypad" on
 * zyperos,adc-joypad): the A cap BTN_EAST and the B cap BTN_SOUTH, X
 * BTN_NORTH and Y BTN_WEST (mainline's rk3566-powkiddy-x55.dts labels, the
 * X35S's lines from ROCKNIX's tree); L2 and R2 plain keys; the sticks'
 * clicks BTN_THUMBL and BTN_THUMBR. No MENU key: the launcher's MENU Button
 * is R3 first (src/menubutton.h). Its two sticks, four ADC axes of
 * -1800..1800 with a flat of 32, as the R36S's: the left one the d-pad on
 * the launcher's screens, the right one its own four. Their dead middle is
 * the R36S's 384 until one is measured. Codes read from the trees, not from
 * evtest on a unit: untried. */
#include "devinput.h"
#include "evcode.h"

static const dev_code X35S_KEYS[] = {
	{ EVC_BTN_DPAD_UP,    IN_UP },     { EVC_BTN_DPAD_DOWN,  IN_DOWN },
	{ EVC_BTN_DPAD_LEFT,  IN_LEFT },   { EVC_BTN_DPAD_RIGHT, IN_RIGHT },
	{ EVC_BTN_EAST,       IN_ACCEPT }, { EVC_BTN_SOUTH,      IN_BACK },
	{ EVC_BTN_NORTH,      IN_X },      { EVC_BTN_WEST,       IN_Y },
	{ EVC_BTN_TL,         IN_L1 },     { EVC_BTN_TR,         IN_R1 },
	{ EVC_BTN_TL2,        IN_L2 },     { EVC_BTN_TR2,        IN_R2 },
	{ EVC_BTN_THUMBL,     IN_L3 },     { EVC_BTN_THUMBR,     IN_R3 },
	{ EVC_BTN_SELECT,     IN_SELECT }, { EVC_BTN_START,      IN_START },
	{ EVC_KEY_VOLUMEUP,   IN_VOLUP },  { EVC_KEY_VOLUMEDOWN, IN_VOLDN },
	{ EVC_KEY_POWER,      IN_POWER },
};

#define X35S_STICK_DEAD 384
#define X35S_INPUT { DEV_KEYS(X35S_KEYS), { \
	{ true, EVC_ABS_X,  EVC_ABS_Y,  IN_LEFT,    X35S_STICK_DEAD }, \
	{ true, EVC_ABS_RX, EVC_ABS_RY, IN_RS_LEFT, X35S_STICK_DEAD } } }
#define X35S_IMAGE_INPUT X35S_INPUT

/* retrogame_joypad as SDL knows it (devinput.h's dev_sdl_pad): BUS_HOST
 * (0x0019), vendor 0x484b, product 0x1101, revision 0x0100, the device
 * tree's, and the CRC-16 of its name, 4d9b, as the G350's. SDL numbers its
 * buttons by their codes: SOUTH b0, EAST (the A cap) b1, NORTH, WEST, the
 * four shoulders, SELECT and START to b9, then THUMBL and THUMBR (it has no
 * MODE), so the d-pad from b12. */
#define X35S_SDL_PAD { "19009b4d4b4800000111000000010000", "retrogame_joypad", "4d9b", 12, 1 }

#endif
