/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef ZYPEROS_X35S_GPIO_H
#define ZYPEROS_X35S_GPIO_H

/* The Powkiddy X35S's GPIO lines (src/device/devgpio.h), as plastron's
 * board/x35s/dts names them: mainline's rk3566-powkiddy-x55.dts (the keys'
 * pins, each pulled up, active low; the volume keys, the three lights, the
 * jack line, the speakers' amplifier, the panel's reset and supply, the
 * host port's 5 V) with the X35S's four face buttons from ROCKNIX's tree
 * (rk3566-powkiddy-x35s-zyperos.dts). A line's number is its bank times 32
 * plus its pin. Read from the trees, untried on a unit. */
#include "devgpio.h"

static const dev_gpio X35S_GPIO[] = {
	{ 128, "gpio4 PA0", "DPAD-UP",    DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_UP },
	{ 129, "gpio4 PA1", "DPAD-DOWN",  DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_DOWN },
	{ 126, "gpio3 PD6", "DPAD-LEFT",  DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_LEFT },
	{ 127, "gpio3 PD7", "DPAD-RIGHT", DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_RIGHT },
	{ 122, "gpio3 PD2", "EAST",       DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_ACCEPT },
	{ 123, "gpio3 PD3", "SOUTH",      DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_BACK },
	{ 124, "gpio3 PD4", "NORTH",      DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_X },
	{ 125, "gpio3 PD5", "WEST",       DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_Y },
	{ 120, "gpio3 PD0", "TL",         DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_L1 },
	{ 118, "gpio3 PC6", "TR",         DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_R1 },
	{ 121, "gpio3 PD1", "TL2",        DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_L2 },
	{ 119, "gpio3 PC7", "TR2",        DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_R2 },
	{ 132, "gpio4 PA4", "SELECT",     DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_SELECT },
	{ 130, "gpio4 PA2", "START",      DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_START },
	{ 135, "gpio4 PA7", "THUMBL",     DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_L3 },
	{ 136, "gpio4 PB0", "THUMBR",     DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "zyperos,adc-joypad", IN_R3 },
	{ 133, "gpio4 PA5", "VOLUMEUP",   DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "gpio-keys", IN_VOLUP },
	{ 131, "gpio4 PA3", "VOLUMEDOWN", DEV_GPIO_KEYS, false, true, DEV_PULL_UP, "gpio-keys", IN_VOLDN },
	{ 140, "gpio4 PB4", "status (red)",     DEV_GPIO_LIGHTS, true, false, DEV_PULL_NONE, "gpio-leds", IN_NONE },
	{ 141, "gpio4 PB5", "power (green)",    DEV_GPIO_LIGHTS, true, false, DEV_PULL_NONE, "gpio-leds", IN_NONE },
	{ 142, "gpio4 PB6", "charging (amber)", DEV_GPIO_LIGHTS, true, false, DEV_PULL_NONE, "gpio-leds", IN_NONE },
	{ 148, "gpio4 PC4", "vcc5v0_host", DEV_GPIO_POWER, true, false, DEV_PULL_UP, "regulator-fixed", IN_NONE },
	{  23, "gpio0 PC7", "vcc_lcd",     DEV_GPIO_POWER, true, false, DEV_PULL_NONE, "regulator-fixed", IN_NONE },
	{ 150, "gpio4 PC6", "hp-det",      DEV_GPIO_OTHER, false, false, DEV_PULL_UP, "simple-audio-card", IN_NONE },
	{ 146, "gpio4 PC2", "spk-amp",     DEV_GPIO_OTHER, true, false, DEV_PULL_NONE, "simple-audio-amplifier", IN_NONE },
	{  29, "gpio0 PD5", "panel reset", DEV_GPIO_OTHER, true, true, DEV_PULL_NONE, "panel", IN_NONE },
};

#endif
