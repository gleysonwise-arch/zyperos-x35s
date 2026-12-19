/* SPDX-License-Identifier: GPL-3.0-only */
/* The Powkiddy X35S as a profile (src/device/profile.h): an RK3566 with its
 * Mali-G52 and RK817 (power, sound, charger), a 3.5 in 640x480 landscape
 * panel in a vertical case, two analog sticks, a headphone jack, speakers on
 * an amplifier fed from the headphone output, two card slots, and no radio
 * of its own.
 *
 * It has no MENU key: the launcher's MENU Button is R3 first, or L3, or
 * SELECT held (src/menubutton.h), and brightness is MENU with a volume key.
 *
 * A port kept outside ZyperOS's repository (zyperos-x35s). Every fact here
 * is read from device trees (mainline's rk3566-powkiddy-x55.dts, ROCKNIX's
 * and dArkOS's X35S trees), none measured on a unit: untried. */
#include "profile.h"
#include "../i18n_ids.h"   /* S_XFER_CABLE_A_TO_C */
#include "x35s_input.h"
#include "x35s_gpio.h"

/* Its core options (src/device/x35s_coreopts.c), linked in its build alone */
extern const dev_default dev_coreopts_x35s[];
/* Its drawing (src/device/x35s_model.c); declared here, td_model.h listing
 * only the handhelds in ZyperOS's own tree */
extern const td_model td_model_x35s;

static const dev_button x35s_buttons[] = {
	{ IN_UP,     "UP",     DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_DOWN,   "DOWN",   DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_LEFT,   "LEFT",   DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_RIGHT,  "RIGHT",  DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_ACCEPT, "A",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_BACK,   "B",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_X,      "X",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_Y,      "Y",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_L1,     "L1",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	{ IN_R1,     "R1",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	{ IN_L2,     "L2",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	{ IN_R2,     "R2",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	/* The sticks, pressed: drawn as the stick, its name on it */
	{ IN_L3,     "L3",     DEV_CAP_STICK,    DEV_ICON_NONE, 0 },
	{ IN_R3,     "R3",     DEV_CAP_STICK,    DEV_ICON_NONE, 0 },
	{ IN_SELECT, "SELECT", DEV_CAP_PILL,     DEV_ICON_NONE, 0 },
	{ IN_START,  "START",  DEV_CAP_PILL,     DEV_ICON_NONE, 0 },
	{ IN_VOLUP,  "VOL+",   DEV_CAP_ROCKER,   DEV_ICON_NONE, 0 },
	{ IN_VOLDN,  "VOL-",   DEV_CAP_ROCKER,   DEV_ICON_NONE, 0 },
	{ IN_POWER,  "POWER",  DEV_CAP_PILL,     DEV_ICON_NONE, 0 },
};

/* The RK3566's two thermal zones as rk356x-base.dtsi names them */
static const char *const x35s_zones[] = { "cpu-thermal", "gpu-thermal", NULL };

const device_profile device_profile_x35s = {
	.id = "x35s",
	.name = "Powkiddy X35S",
	.short_name = "X35S",
	/* Mainline Linux with ROCKNIX's patches, as the Pixel 2's, and ROCKNIX's
	 * X35S device tree */
	.kernel = "ROCKNIX",
	.userdata = "x35s",
	.boot_label = "X35SBOOT",
	.screen = {
		/* 640x480 landscape as it scans (the tree's panel, rotation 0).
		 * Its glass: 3.5 in at 4:3, the panel description's 70 x 52 mm,
		 * taken as the R36S's 70.0 x 52.5 until one is measured */
		.panel_w = 640, .panel_h = 480, .turn = 0,
		.active_w_mm = 70.0f, .active_h_mm = 52.5f,
		.aspect_w = 4, .aspect_h = 3,
		.still = true,
	},
	.chords = {
		.bright = DEV_BRIGHT_MENU_VOL,
		.menu_on_release = true,
		.lr2_taps = false,
		.home_chord = true,
		.battery_chord = false,
		.stick_dpad = true,
	},
	.input = X35S_INPUT,
	.sdl_pad = X35S_SDL_PAD,
	.buttons = x35s_buttons,
	.n_buttons = (int)(sizeof x35s_buttons / sizeof x35s_buttons[0]),
	.model = &td_model_x35s,
	.bluetooth = false,
	/* Panfrost on the Mali-G52, the Pixel 2's GPU paths */
	.gpu_shaders = true,
	.gpu_frames = true,
	.coreopts = dev_coreopts_x35s,
	/* Two speakers in its tree's routing (Speaker Amp OUTL and OUTR) */
	.speaker_mono = false,
	/* No motor in its trees */
	.rumble = false,
	/* Its pad driver takes no gains (plastron's board/x35s/patches/linux) */
	.stick_gains = false,
	/* Not until each is tried on one */
	.player2 = false,
	.link_wifi = false,
	.link_cable = false,
	/* Two USB-C ports: the one that charges, whose data lines are taken to
	 * be the RK3566's OTG controller's (a USB device for a computer: File
	 * Transfer over the cable, as on the Pixel 2, by the PHY's own charger
	 * detection), and a host port of its own for a Wi-Fi adapter. Read from
	 * the trees (usb_host0_xhci on usb2phy0_otg, usb_host1_xhci with
	 * vcc5v0_host), untried */
	.usb_shared_port = false,
	/* Two card slots: TF1 (sdmmc0, the system card, mmcblk0) and TF2
	 * (sdmmc2, mmcblk1 by its tree's aliases), which plastron's cardslot
	 * mounts (board/x35s's /etc/default/cardslot). Untried */
	.card_slots = 2,
	.slot2_name = "TF2",
	/* It charges through the RK817's own input, as the Pixel 2: the charge
	 * limit is the same kernel patch on the same driver (plastron's
	 * 9-px2-rk817-charge-limit), and MENU shows it only where the kernel
	 * has its file (plat_charge_limit_supported). Untried */
	.no_charge_limit = false,
	/* The RK3566's display controller is another (VOP2): Screen Colors'
	 * gamma table is untried on it */
	.screen_colors = false,
	.side_lights = 0,
	.wifi = DEV_WIFI_ADAPTER,
	.thermal_zones = x35s_zones,
	.batt_empty_mv = 0,
	.gpio = X35S_GPIO,
	.n_gpio = (int)(sizeof X35S_GPIO / sizeof X35S_GPIO[0]),
	/* The host port's 5 V: vcc5v0_host, its PHY's phy-supply
	 * (rk3566-powkiddy-x55.dts) */
	.usb_5v = "vcc5v0_host",
};
