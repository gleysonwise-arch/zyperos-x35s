/* SPDX-License-Identifier: GPL-3.0-only */
/* The Powkiddy X35S's 3D drawing as data (src/device/td_model.h), in
 * millimetres: for now the R36S's measures (src/device/r36s_model.c, a
 * vertical handheld of nearly the same size and layout: the glass on top,
 * the d-pad and A B X Y under it, SELECT and START, the two sticks at the
 * bottom, four shoulders on the back ledge) without the R36S's FN key,
 * drawn by the R36S's art (src/tourdevice.c). Not measured on an X35S: a
 * volunteer with one in hand and calipers gives it its own numbers. No
 * SDL. */
#include "td_model.h"

extern const td_model td_model_x35s;

static const td_part x35s_parts[] = {
	/* Its half span, 21.5 across; the arms 7.5 wide */
	{ TD_DPAD,   TD_FACE_FRONT, -25.0f, -13.5f,  10.75f },
	/* The diamond about (25.6, -14.1), each key 8.0 from it, 7.2 across */
	{ TD_A,      TD_FACE_FRONT,  33.6f, -14.1f,  3.6f },
	{ TD_B,      TD_FACE_FRONT,  25.6f, -22.1f,  3.6f },
	{ TD_X,      TD_FACE_FRONT,  25.6f,  -6.1f,  3.6f },
	{ TD_Y,      TD_FACE_FRONT,  17.6f, -14.1f,  3.6f },
	/* SELECT and START, either side of the middle (no FN key here) */
	{ TD_SELECT, TD_FACE_FRONT,  -7.4f, -30.4f,  3.6f },
	{ TD_START,  TD_FACE_FRONT,   7.4f, -30.4f,  3.6f },
	/* The sticks' caps, 15 across in their 22 mm wells, pressed as L3 and
	 * R3 (and the left one moving as the d-pad, src/device/pixel2.c) */
	{ TD_L3,     TD_FACE_FRONT, -26.3f, -38.6f,  7.5f },
	{ TD_R3,     TD_FACE_FRONT,  26.3f, -38.6f,  7.5f },
	/* POWER on the left side, a pill 8.0 long; the volume rocker on the
	 * right, its two halves 6.6 long each, meeting at z 39.7 */
	{ TD_POWER,  TD_FACE_LEFT,   -5.75f, 40.0f,  4.0f },
	{ TD_VOLUP,  TD_FACE_RIGHT,  -5.75f, 43.0f,  3.3f },
	{ TD_VOLDN,  TD_FACE_RIGHT,  -5.75f, 36.4f,  3.3f },
	/* Tall paddles on the back ledge (the grip's top, z 9.5, 50 mm under
	 * the top edge), standing up to 21.0 (38 mm under it): their half
	 * widths, L1 and R1 15.0 wide near the body's edges, L2 and R2 14.4
	 * wide beside them, 12 mm apart in the middle */
	{ TD_L1,     TD_FACE_LEDGE, -30.7f,  21.0f,  7.5f },
	{ TD_L2,     TD_FACE_LEDGE, -13.1f,  21.0f,  7.2f },
	{ TD_R2,     TD_FACE_LEDGE,  13.1f,  21.0f,  7.2f },
	{ TD_R1,     TD_FACE_LEDGE,  30.7f,  21.0f,  7.5f },
};

/* Drawn flat (td_model.h): desk mode's window and the Simulator's. The
 * white R36S of the product sheet: a light body, black keys, A B X Y's
 * letters on their caps, FN printed over its key and SELECT and START
 * under theirs, the two sticks, no side lights. */
static const td_flat_key x35s_flat_keys[] = {
	{ .key = TD_X, .label = "X", .hint = TD_HINT_ABOVE },
	{ .key = TD_Y, .label = "Y", .hint = TD_HINT_LEFT },
	{ .key = TD_A, .label = "A", .hint = TD_HINT_RIGHT },
	{ .key = TD_B, .label = "B", .hint = TD_HINT_BELOW },
	{ .key = TD_SELECT, .under = "SELECT", .hint = TD_HINT_LEFT },
	{ .key = TD_START, .under = "START", .hint = TD_HINT_RIGHT },
	{ .key = TD_L1, .label = "L1", .hint = TD_HINT_ON },
	{ .key = TD_L2, .label = "L2", .hint = TD_HINT_ON },
	{ .key = TD_R2, .label = "R2", .hint = TD_HINT_ON },
	{ .key = TD_R1, .label = "R1", .hint = TD_HINT_ON },
	{ .key = TD_VOLUP, .label = "+", .hint = TD_HINT_LEFT },
	{ .key = TD_VOLDN, .label = "-", .hint = TD_HINT_LEFT },
	{ .key = TD_POWER, .hint = TD_HINT_RIGHT },
};
static const td_flat_label x35s_flat_labels[] = {
	{ "POWER", -43.6f, 40.0f, true }, { "VOL", 43.6f, 39.7f, true },
};
/* The sticks, at the bottom either side: their wells 22 across, their caps
 * 15 (no keys of the launcher's: drawn, never pressed) */
static const td_flat_stick x35s_flat_sticks[] = {
	{ -26.3f, -38.6f, 11.0f, 7.5f }, { 26.3f, -38.6f, 11.0f, 7.5f },
};
static const td_flat x35s_flat = {
	.corner = 4.5f,
	.margin_x = 6.0f, .margin_top = 4.0f, .margin_bottom = 2.5f,
	.glass = { 0, 31.2f, 77.0f, 55.6f }, .glass_r = 2.0f,
	/* 3.5 in at 4:3 */
	.screen = { 0, 31.2f, 70.0f, 52.5f },
	.dpad_arm = 3.75f,
	.side_out = 0.8f, .side_w = 3.0f, .shoulder_rise = 0.65f, .shoulder_h = 3.6f,
	.body_hi = 0xF4F4F1, .body = 0xE5E5E1, .body_lo = 0xD0D0CB, .recess_c = 0xC6C6C1,
	.cap = 0x2A2B2E, .cap_down = 0x141517, .marking = 0x6A6D72, .glass_c = 0x0A0B0D, .light_off = 0xC6C6C1,
	.keys = x35s_flat_keys, .n_keys = (int)(sizeof x35s_flat_keys / sizeof x35s_flat_keys[0]),
	.labels = x35s_flat_labels, .n_labels = (int)(sizeof x35s_flat_labels / sizeof x35s_flat_labels[0]),
	.sticks = x35s_flat_sticks, .n_sticks = (int)(sizeof x35s_flat_sticks / sizeof x35s_flat_sticks[0]),
};

const td_model td_model_x35s = {
	.name = "Powkiddy X35S",
	.art = TD_ART_R36S,
	.body_w = 80.0f,
	.body_h = 119.0f,
	/* FN, SELECT and START are the middle; Y, at 17.6, is the right's */
	.lean_centre = 11.0f,
	.parts = x35s_parts,
	.n_parts = (int)(sizeof x35s_parts / sizeof x35s_parts[0]),
	/* The Brick's views, a little smaller for its 119 mm against the
	 * Brick's 109.9, so it is as tall in the tutorial's column */
	.front = { 10.0f, 2.4f, 0.0f },
	.right = { 52.0f, 2.65f, 0.0f },
	.left = { -52.0f, 2.65f, 0.0f },
	.both = { 10.0f, 2.4f, 0.0f },
	.top = { 10.0f, 2.4f, 0.0f },
	/* Round to the back the right side's way and tilted, as the Brick */
	.back = { 160.0f, 2.25f, 20.0f },
	.tab = { 10.0f, 2.1f, 0.0f },
	/* Every vertex of every pose and turn, a halo's faint edge too, as
	 * --handheld-box measures it under --device r36s (src/tourdevice.c,
	 * td_box_holds), with a unit or more to spare: the tutorial's reaches
	 * x 11.2 to 255.3 and y 100.0 to 422.9 on the screen, the Controls
	 * tab's x -107.2 to 110.7 and y -144.2 to 143.0 about its middle */
	.keep_tour = { 10, 85, 256, 354 },
	.keep_tab = { 111, 148, 226, 300 },
	.flat = &x35s_flat,
};
