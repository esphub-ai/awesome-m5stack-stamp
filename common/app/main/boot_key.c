// SPDX-License-Identifier: MIT
#include <stdbool.h>
#include <stdint.h>
#include "driver/gpio.h"
#include "esp_rom_sys.h"

#ifdef BOOT_KEY_GPIO
// The key is a GPIO to ground. Input-only pads (ESP32 GPIO34-39) rely on the board's external pull-up.
static bool boot_key_held(void)
{
    const gpio_config_t input = {
        .pin_bit_mask = 1ULL << BOOT_KEY_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_IS_VALID_OUTPUT_GPIO(BOOT_KEY_GPIO) ? GPIO_PULLUP_ENABLE : GPIO_PULLUP_DISABLE,
    };
    if (gpio_config(&input) != ESP_OK) return false;
    esp_rom_delay_us(30);  // Let the input settle before sampling.
    bool held = gpio_get_level(BOOT_KEY_GPIO) == 0;
    for (unsigned i = 0; held && i < 5; ++i) {
        esp_rom_delay_us(10000);
        held = gpio_get_level(BOOT_KEY_GPIO) == 0;
    }
    gpio_reset_pin(BOOT_KEY_GPIO);
    return held;
}
#else
#include "driver/i2c_master.h"

#define KEY_MASK (1U << 1)

static bool update_register(i2c_master_dev_handle_t device, uint8_t reg, uint8_t mask, uint8_t value)
{
    uint8_t original;
    if (i2c_master_transmit_receive(device, &reg, 1, &original, 1, 10) != ESP_OK) return false;
    uint8_t updated = (original & ~mask) | value;
    if (updated == original) return true;
    const uint8_t command[] = {reg, updated};
    return i2c_master_transmit(device, command, sizeof(command), 10) == ESP_OK;
}

// BtnB is routed through PI4IOE5V6408. Read the physical input, including keys held before reset.
static bool boot_key_held(void)
{
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = GPIO_NUM_13, .scl_io_num = GPIO_NUM_15,
        .clk_source = I2C_CLK_SRC_DEFAULT, .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus;
    if (i2c_new_master_bus(&bus_config, &bus) != ESP_OK) return false;
    const i2c_device_config_t config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7, .device_address = 0x43, .scl_speed_hz = 100000,
    };
    i2c_master_dev_handle_t device;
    bool held = false;
    if (i2c_master_bus_add_device(bus, &config, &device) == ESP_OK) {
        const uint8_t input_register = 0x0f;
        bool configured = update_register(device, 0x03, 0x02, 0x00) &&
            update_register(device, 0x0d, 0x02, 0x02) &&
            update_register(device, 0x0b, 0x02, 0x02);
        for (unsigned sample = 0; configured && sample <= 5; ++sample) {
            uint8_t bits;
            held = i2c_master_transmit_receive(device, &input_register, 1, &bits, 1, 10) == ESP_OK &&
                   (bits & KEY_MASK) == 0;
            if (!held || sample == 5) break;
            esp_rom_delay_us(10000);
        }
        i2c_master_bus_rm_device(device);
    }
    i2c_del_master_bus(bus);
    return held;
}

#endif

#include "eh_agent.h"
#include "esp_log.h"
#include "nvs_flash.h"

void __real_app_main(void);

// Run before the application starts its network, display, or peripheral drivers.
void __wrap_app_main(void)
{
    if (boot_key_held()) {
        esp_err_t err = nvs_flash_init();
        if (err == ESP_OK) err = eh_enter_bootloader();
        if (err != ESP_OK) ESP_LOGE("boot_key", "Recovery failed: %s", esp_err_to_name(err));
    }
    __real_app_main();
}
