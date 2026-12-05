// SPDX-License-Identifier: MIT
// Hardware-independent part of Stamp LED Web: LED effects, the button state
// machine and the JSON state API. The host simulation compiles this file unchanged.
//
// "rgb" boards (Stamp-C3, Stamp-C3U) have an SK6812 RGB LED. The Stamp-C5 has a
// single blue LED: it gets the effects that need no color, and its color is fixed.
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    LED_EFFECT_RAINBOW,
    LED_EFFECT_BREATHE,
    LED_EFFECT_SOLID,
    LED_EFFECT_BLINK,
    LED_EFFECT_CANDLE,
    LED_EFFECT_OFF,
    LED_EFFECT_COUNT,
} led_effect_t;

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} led_rgb_t;

// What the user chooses. Brightness is a percentage.
typedef struct {
    led_effect_t effect;
    led_rgb_t color; // Used by the breathe, solid and blink effects
    uint8_t brightness;
} led_settings_t;

// RGB boards start with Rainbow at 30 %, the single-color LED with Breathe at 100 %.
led_settings_t led_settings_default(bool rgb);
// True if saved settings can be used on this board.
bool led_settings_valid(const led_settings_t *settings, bool rgb);

// "rainbow", "breathe", ...: the names used by the web API and the led command.
const char *led_effect_id(led_effect_t effect);
// "Rainbow", "Breathe", ...: the names shown in the web page.
const char *led_effect_label(led_effect_t effect);
bool led_effect_parse(const char *id, led_effect_t *out);
bool led_effect_uses_color(led_effect_t effect);
// Rainbow needs an RGB LED; everything else works on a single-color LED.
bool led_effect_supported(led_effect_t effect, bool rgb);

// Holding the button steps through these colors.
#define LED_PALETTE_SIZE 8
#define LED_STATUS_JSON_MAX 768
extern const led_rgb_t led_palette[LED_PALETTE_SIZE];
// The palette color after the first palette entry equal to current, or the first entry.
led_rgb_t led_palette_next(led_rgb_t current);

void led_color_to_hex(led_rgb_t color, char out[8]);
// Accepts "#rrggbb" or "rrggbb".
bool led_color_parse(const char *text, led_rgb_t *out);

// The 8-bit color the effect shows at now_ms, before the brightness is applied.
led_rgb_t led_effect_color(const led_settings_t *settings, uint64_t now_ms);
// What the LED shows at now_ms: the effect color scaled by the brightness.
led_rgb_t led_output_rgb(const led_settings_t *settings, uint64_t now_ms);
// PWM duty (0..max_duty) of a single-color LED at now_ms.
uint32_t led_output_duty(const led_settings_t *settings, uint64_t now_ms, uint32_t max_duty);

// Button: debounced. A short press is a click, a 0.7 s hold a long press, and a
// 5 s hold asks for the EspHub Bootloader.
typedef enum {
    LED_BTN_NONE,
    LED_BTN_CLICK,
    LED_BTN_LONG_PRESS,
    LED_BTN_BOOTLOADER,
} led_btn_event_t;

#define LED_BTN_DEBOUNCE_MS 30
#define LED_BTN_LONG_PRESS_MS 700
#define LED_BTN_BOOTLOADER_MS 5000

typedef struct {
    bool raw;                  // Last sampled level, true while pressed
    bool pressed;              // Debounced level
    bool long_reported;        // The current press already fired LED_BTN_LONG_PRESS
    bool bootloader_reported;  // The current press already fired LED_BTN_BOOTLOADER
    uint64_t raw_since;        // When raw last changed
    uint64_t press_at;         // When the debounced press started
} led_button_t;

void led_button_init(led_button_t *button, bool pressed, uint64_t now_ms);
led_btn_event_t led_button_update(led_button_t *button, bool pressed, uint64_t now_ms);

// What a click and a long press do. Effects the board cannot show are skipped, and
// on a single-color LED a long press does nothing.
void led_settings_next_effect(led_settings_t *settings, bool rgb);
void led_settings_next_color(led_settings_t *settings, bool rgb);

// Applies a JSON object such as {"effect":"solid","color":"#00ff88","brightness":50}
// or {"next":"effect"}. Fields that are absent keep their value. On error the settings
// are unchanged and err holds a message.
bool led_settings_apply_json(led_settings_t *settings, bool rgb, const char *json, char *err, size_t err_len);

typedef struct {
    const char *board;   // "Stamp-C3"
    const char *led;     // "SK6812 RGB LED on GPIO2"
    const char *button;  // "Button on GPIO3", or NULL without a user button
    bool rgb;
    const char *ip;      // "" while offline
    bool hub_connected;
} led_status_info_t;

// {"board":...,"led":...,"button":...,"rgb":true,"effect":...,"effects":[...],"palette":[...],
//  "color":"#rrggbb","brightness":30,"ip":...,"hub":true}
// Only the board's effects are listed, and a single-color LED has an empty palette.
// Returns the length like snprintf.
int led_status_json(const led_settings_t *settings, const led_status_info_t *info, char *buf, size_t len);

#ifdef __cplusplus
}
#endif
