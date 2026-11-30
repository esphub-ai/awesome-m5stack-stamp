# awesome-m5stack-stamp

EspHub projects and firmware examples for the **M5Stack Stamp** series (`m5stack/stamp-s3`, `m5stack/stamp-s3bat`, `m5stack/stamp-c6lora`, `m5stack/stamplc`).

## Supported Boards

| Board ID | Model | SoC | Flash | `m5_board_id` |
|---|---|---|---|---|
| `m5stack/stamp-s3` | M5Stack Stamp-S3 | `esp32s3` | 8 MB (Quad) | `136` |
| `m5stack/stamp-s3bat` | M5Stack Stamp-S3Bat | `esp32s3` | 8 MB (Quad) | — |
| `m5stack/stamp-c6lora` | M5Stack Stamp C6LoRa | `esp32c6` | 16 MB (Quad) | — |
| `m5stack/stamplc` | M5Stack StamPLC | `esp32s3` | 8 MB (Quad) | `21` |

## Projects (0)

No native ESP-IDF projects yet. Arduino and UiFlow example ports are not carried in this repository; projects added here are native ESP-IDF apps that pull upstream code through FetchContent with minimal patches.

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|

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
| `m5stack/stamplc` | BtnB |

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
