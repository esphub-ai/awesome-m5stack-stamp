// SPDX-License-Identifier: MIT
// The LED and the button of each Stamp board, from M5Stack's schematics and pin maps
// (docs.m5stack.com/en/core/stamp_c3, stamp_c3u and Stamp-C5).
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "led_logic.h"
#include "sdkconfig.h"

#if CONFIG_STAMP_LED_WEB_BOARD_C3
// SK6812 DIN on GPIO2; button S2 from GPIO3 to GND, no external pull-up.
#define BOARD_NAME "Stamp-C3"
#define BOARD_LED "SK6812 RGB LED on GPIO2"
#define BOARD_BUTTON "button on GPIO3"
#define BOARD_RGB 1
#define PIN_LED 2
#define PIN_BUTTON 3
#elif CONFIG_STAMP_LED_WEB_BOARD_C3U
// SK6812 DIN on GPIO2; button S2 from GPIO9 (BOOT strap, 10K pull-up) to GND.
#define BOARD_NAME "Stamp-C3U"
#define BOARD_LED "SK6812 RGB LED on GPIO2"
#define BOARD_BUTTON "button on GPIO9"
#define BOARD_RGB 1
#define PIN_LED 2
#define PIN_BUTTON 9
#elif CONFIG_STAMP_LED_WEB_BOARD_C5
// No RGB LED and no user button. The blue LED D1 runs from 3V3 through 1K into
// GPIO28, which is also the BOOT strap: driving GPIO28 low lights it.
#define BOARD_NAME "Stamp-C5"
#define BOARD_LED "blue LED on GPIO28 (BOOT)"
#define BOARD_BUTTON NULL
#define BOARD_RGB 0
#define PIN_LED 28
#define PIN_BUTTON -1
#else
#error "Unsupported board: build for m5stack/stamp-c3, m5stack/stamp-c3u or m5stack/stamp-c5"
#endif

// LED dark, button input. Call first so the LED is dark during start-up.
void led_board_init(void);
// Shows the settings at now_ms: an RGB color on the SK6812, a PWM level on the blue LED.
void led_board_led_show(const led_settings_t *settings, uint64_t now_ms);
// False on a board without a user button.
bool led_board_button_pressed(void);
