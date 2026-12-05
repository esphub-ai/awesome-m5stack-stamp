# awesome-m5stack-stamp

EspHub projects and firmware examples for the **M5Stack Stamp** series (`m5stack/stamp-s3`, `m5stack/stamp-s3bat`, `m5stack/stamp-c6lora`, `m5stack/stamplc`).

## On EspHub

[EspHub](https://esphub.ai) gives coding agents such as Claude Code, Codex, and Cursor MCP tools to build, wirelessly OTA-flash, roll back, and remotely access ESP32 boards. The projects in this repository are published to the EspHub catalog and can be installed over the air.

- **Board pages:** [M5Stack Stamp-S3](https://esphub.ai/boards/m5stack/stamp-s3) · [M5Stack Stamp-S3Bat](https://esphub.ai/boards/m5stack/stamp-s3bat) · [M5Stack Stamp C6LoRa](https://esphub.ai/boards/m5stack/stamp-c6lora) · [M5Stack StamPLC](https://esphub.ai/boards/m5stack/stamplc) · [M5Stack Stamp-C3](https://esphub.ai/boards/m5stack/stamp-c3) · [M5Stack Stamp-C3U](https://esphub.ai/boards/m5stack/stamp-c3u) · [M5Stack Stamp-C5](https://esphub.ai/boards/m5stack/stamp-c5) · [M5Stack Stamp-Pico](https://esphub.ai/boards/m5stack/stamp-pico)
- **Project pages:** [Stamp LED Web](https://esphub.ai/projects/stamp-led-web)
- **Compare:** [ESP32-S3 boards with display](https://esphub.ai/boards/best/esp32-s3-display) · [Wi-Fi 6 / Thread / Zigbee boards](https://esphub.ai/boards/best/esp32-wifi6-thread)
- **Browse:** [All M5Stack boards](https://esphub.ai/boards/m5stack) · [All ESP32 boards](https://esphub.ai/boards) · [All projects](https://esphub.ai/projects)

## Supported Boards

| Board ID | Model | SoC | Flash | `m5_board_id` |
|---|---|---|---|---|
| `m5stack/stamp-c3` | M5Stack Stamp-C3 | `esp32c3` | 4 MB (Quad) | `134` |
| `m5stack/stamp-c3u` | M5Stack Stamp-C3U | `esp32c3` | 4 MB (Quad) | `135` |
| `m5stack/stamp-c5` | M5Stack Stamp-C5 | `esp32c5` | 4 MB (Quad) | — |
| `m5stack/stamp-pico` | M5Stack Stamp-Pico | `esp32` | 4 MB (Quad) | `133` |
| `m5stack/stamp-s3` | M5Stack Stamp-S3 | `esp32s3` | 8 MB (Quad) | `136` |
| `m5stack/stamp-s3bat` | M5Stack Stamp-S3Bat | `esp32s3` | 8 MB (Quad) | — |
| `m5stack/stamp-c6lora` | M5Stack Stamp C6LoRa | `esp32c6` | 16 MB (Quad) | — |
| `m5stack/stamplc` | M5Stack StamPLC | `esp32s3` | 8 MB (Quad) | `21` |

## Projects (1)

Arduino and UiFlow example ports are not carried in this repository. Projects here are native ESP-IDF apps: our own, or upstream code pulled through FetchContent with minimal patches.

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|
| [`stamp-led-web`](projects/stamp-led-web) | Stamp LED Web | `m5stack/stamp-c3`, `m5stack/stamp-c3u`, `m5stack/stamp-c5` | `c1970b97-3c24-4bb4-8b8f-5131fc71af3d` |

A project can add `sdkconfig.defaults.<board>` (for example `sdkconfig.defaults.stamp-c3u`); `scripts/build.py` appends it after the project's `sdkconfig.defaults` when it builds that board.

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```

## Return to EspHub Bootloader

Hold the listed button while powering on the board. Keep it pressed until the application samples it at startup.

| Board | Button |
|---|---|
| `m5stack/stamp-c3` | User button (GPIO 3) |
| `m5stack/stamp-c3u` | In-app action. Holding the GPIO 9 button at reset selects ROM download mode. |
| `m5stack/stamp-c5` | In-app action. Holding BOOT at reset selects ROM download mode. |
| `m5stack/stamp-pico` | User button (GPIO 39) |
| `m5stack/stamplc` | BtnB |

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
