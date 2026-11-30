# awesome-m5stack-stamp

EspHub projects and firmware examples for the **M5Stack Stamp** series (`m5stack/stamp-s3`, `m5stack/stamp-s3bat`, `m5stack/stamp-c6lora`, `m5stack/stamplc`).

## Supported Boards

| Board ID | Model | SoC | Flash | `m5_board_id` |
|---|---|---|---|---|
| `m5stack/stamp-s3` | M5Stack Stamp-S3 | `esp32s3` | 8 MB (Quad) | `136` |
| `m5stack/stamp-s3bat` | M5Stack Stamp-S3Bat | `esp32s3` | 8 MB (Quad) | — |
| `m5stack/stamp-c6lora` | M5Stack Stamp C6LoRa | `esp32c6` | 16 MB (Quad) | — |
| `m5stack/stamplc` | M5Stack StamPLC | `esp32s3` | 8 MB (Quad) | `21` |

## Projects

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|
| `color-button` | Stamp-S3 Color Button | `m5stack/stamp-s3` | `58191726-3501-478a-a48d-07be1b4b044f` |
| `display` | StamPLC Display | `m5stack/stamplc` | `e6439d09-e73a-45b0-8e5d-f3d28c15b770` |
| `stamp-c6lora-hello-serial` | Stamp C6LoRa Hello Serial | `m5stack/stamp-c6lora` | `250be858-a648-4cb7-88f1-0fad63f8e3d8` |
| `stamp-s3bat-hello-serial` | Stamp-S3Bat Hello Serial | `m5stack/stamp-s3bat` | `6c42b959-3a72-4371-a41d-c24826a3e719` |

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
