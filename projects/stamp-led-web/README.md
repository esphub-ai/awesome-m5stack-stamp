# Stamp LED Web

Control the onboard LED of an M5Stack Stamp-C3, Stamp-C3U or Stamp-C5 from its button, a web page or EspHub. One source builds for all three boards; `led_web/led_board.h` holds the pins and `sdkconfig.defaults.<board>` selects the board.

## Boards

| Board | LED | Button | Source |
|---|---|---|---|
| `m5stack/stamp-c3` | SK6812 RGB LED, DIN on GPIO2 | GPIO3 to GND (internal pull-up) | [Stamp-C3 docs](https://docs.m5stack.com/en/core/stamp_c3): "SK6812 & Button" table and schematic |
| `m5stack/stamp-c3u` | SK6812 RGB LED, DIN on GPIO2 | GPIO9 to GND (10K pull-up, BOOT strap) | [Stamp-C3U docs](https://docs.m5stack.com/en/core/stamp_c3u): "SK6812, Button" table and schematic |
| `m5stack/stamp-c5` | Blue LED D1: 3V3 → LED → 1K → GPIO28, lit while GPIO28 is low | None | [Stamp-C5 docs](https://docs.m5stack.com/en/core/Stamp-C5) and [schematic V0.3](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1258/S016_StampC5_V0.3_SCH_PDF_20260207_2026_02_07_11_34_57.pdf) |

The Stamp-C5 has no programmable RGB LED and no user button. Its only light is the blue BOOT indicator on GPIO28, so the app dims and animates that LED with PWM. It offers the effects that need no color (Breathe, Solid, Blink, Candle, Off) and is controlled from the web page and EspHub only. GPIO28 is also the BOOT strap: the app releases it before every restart.

## Button (Stamp-C3, Stamp-C3U)

| Action | Result |
|---|---|
| Click | Next effect: Rainbow, Breathe, Solid, Blink, Candle, Off |
| Hold 0.7 s | Next palette color. Rainbow, Candle and Off switch to Solid so the color shows. |
| Hold 5 s | Return to the EspHub Bootloader |

Settings are saved 2 s after the last change and restored at boot.

## Web page

- LAN: `http://<device-ip>/`. The address is logged and sent as the `web_ready` EspHub event when Wi-Fi is up.
- Anywhere: `https://<device-slug>.esphub.sh` through the EspHub tunnel, signed in with the EspHub account that owns the board. The Stamp boards have no PSRAM, so the tunnel uses `EH_TUNNEL_CONFIG_NO_PSRAM()` and reserves about 47 KiB of internal RAM at boot. If that fails, the app logs it and stays LAN-only.

The page polls the board every 2 s, so button presses show up in the browser. It also has a **Return to EspHub Bootloader** button.

### API

| Method | Path | Body | Response |
|---|---|---|---|
| `GET` | `/api/state` | | Status JSON |
| `POST` | `/api/state` | `{"effect":"solid","color":"#00ff88","brightness":50}` or `{"next":"effect"}` / `{"next":"color"}`. Absent fields are kept. | Status JSON, or `400` with `{"ok":false,"error":...}` |
| `POST` | `/api/bootloader` | | `{"ok":true}`, then the board restarts into the EspHub Bootloader |

Status JSON: `{"board":"Stamp-C3","led":"SK6812 RGB LED on GPIO2","button":"button on GPIO3","rgb":true,"effect":"solid","effects":[...],"palette":[...],"color":"#00ff88","brightness":50,"ip":"192.168.1.42","hub":true}`. On the Stamp-C5, `rgb` is `false`, `button` is `null`, Rainbow is not listed, the palette is empty, and color changes and Rainbow are rejected with `400`.

## EspHub

- `devices_send` payloads: `"status"`, `"next"`, or the same object as `POST /api/state`. A message with an ID gets the status JSON as its reply.
- Console command: `led [status|next|effect <name>|color <#rrggbb|next>|brightness <0..100>]` (no `color` on the Stamp-C5).
- Every change is logged with `ESP_LOGI` and sent as an `led_state` event with its source (`button`, `web`, `esphub` or `command`).
