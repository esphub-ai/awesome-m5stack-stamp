// SPDX-License-Identifier: MIT
#include "led_board.h"

#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_system.h"

#if BOARD_RGB
#include "led_strip.h"
#else
#include "driver/ledc.h"
#endif

static const char *TAG = "led_board";

#if BOARD_RGB

static led_strip_handle_t s_strip;
static led_rgb_t s_shown;
static bool s_shown_valid;

static void led_init(void)
{
    const led_strip_config_t strip_config = {
        .strip_gpio_num = PIN_LED,
        .max_leds = 1,
        .led_pixel_format = LED_PIXEL_FORMAT_GRB,
        .led_model = LED_MODEL_SK6812,
    };
    const led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = 10 * 1000 * 1000,
    };
    esp_err_t err = led_strip_new_rmt_device(&strip_config, &rmt_config, &s_strip);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "SK6812 on GPIO%d failed: %s", PIN_LED, esp_err_to_name(err));
        s_strip = NULL;
        return;
    }
    led_strip_clear(s_strip);
}

void led_board_led_show(const led_settings_t *settings, uint64_t now_ms)
{
    if (!s_strip) return;
    led_rgb_t c = led_output_rgb(settings, now_ms);
    if (s_shown_valid && c.r == s_shown.r && c.g == s_shown.g && c.b == s_shown.b) return;
    if (led_strip_set_pixel(s_strip, 0, c.r, c.g, c.b) == ESP_OK && led_strip_refresh(s_strip) == ESP_OK) {
        s_shown = c;
        s_shown_valid = true;
    }
}

// Restarts, including into the EspHub Bootloader, leave the LED dark.
static void led_shutdown(void)
{
    if (s_strip) led_strip_clear(s_strip);
}

#else // Single blue LED, lit while GPIO28 is low

#define LED_SPEED LEDC_LOW_SPEED_MODE
#define LED_TIMER LEDC_TIMER_0
#define LED_CHANNEL LEDC_CHANNEL_0
#define LED_DUTY_BITS 13
#define LED_DUTY_MAX ((1U << LED_DUTY_BITS) - 1)

static bool s_ready;
static uint32_t s_shown = UINT32_MAX;

static void led_init(void)
{
    const ledc_timer_config_t timer = {
        .speed_mode = LED_SPEED,
        .duty_resolution = LED_DUTY_BITS,
        .timer_num = LED_TIMER,
        .freq_hz = 4000,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    // Inverted output: duty 0 keeps GPIO28 high, so the LED is dark and BOOT reads high.
    const ledc_channel_config_t channel = {
        .gpio_num = PIN_LED,
        .speed_mode = LED_SPEED,
        .channel = LED_CHANNEL,
        .timer_sel = LED_TIMER,
        .duty = 0,
        .flags.output_invert = 1,
    };
    esp_err_t err = ledc_timer_config(&timer);
    if (err == ESP_OK) err = ledc_channel_config(&channel);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Blue LED on GPIO%d failed: %s", PIN_LED, esp_err_to_name(err));
        return;
    }
    s_ready = true;
}

void led_board_led_show(const led_settings_t *settings, uint64_t now_ms)
{
    if (!s_ready) return;
    uint32_t duty = led_output_duty(settings, now_ms, LED_DUTY_MAX);
    if (duty == s_shown) return;
    if (ledc_set_duty(LED_SPEED, LED_CHANNEL, duty) == ESP_OK && ledc_update_duty(LED_SPEED, LED_CHANNEL) == ESP_OK) {
        s_shown = duty;
    }
}

// GPIO28 is the BOOT strap. Release it to its pull-up before any restart.
static void led_shutdown(void)
{
    gpio_reset_pin(PIN_LED);
}

#endif

void led_board_init(void)
{
    led_init();
#if PIN_BUTTON >= 0
    const gpio_config_t button = {
        .pin_bit_mask = 1ULL << PIN_BUTTON,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    esp_err_t err = gpio_config(&button);
    if (err != ESP_OK) ESP_LOGE(TAG, "Button on GPIO%d failed: %s", PIN_BUTTON, esp_err_to_name(err));
#endif
    esp_err_t shutdown = esp_register_shutdown_handler(led_shutdown);
    if (shutdown != ESP_OK) ESP_LOGW(TAG, "No LED shutdown handler: %s", esp_err_to_name(shutdown));
}

bool led_board_button_pressed(void)
{
#if PIN_BUTTON >= 0
    return gpio_get_level(PIN_BUTTON) == 0;
#else
    return false;
#endif
}
