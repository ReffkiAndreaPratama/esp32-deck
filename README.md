# ESP32 Hardware Deck

A physical stream deck: a touch TFT screen on the ESP32 shows the buttons from
[Phone Stream Deck](https://github.com/ReffkiAndreaPratama/phone-streamdeck)
running on the PC, and tapping the screen runs the same action as pressing the button
on the phone.

```
ESP32 + touch TFT ──Wi-Fi──► PC (phone-streamdeck :8735) ──► PC actions
```

![Platform: ESP32](https://img.shields.io/badge/platform-ESP32-E7352C)
![Arduino: TFT_eSPI · XPT2046 · ArduinoJson](https://img.shields.io/badge/libraries-TFT__eSPI%20%C2%B7%20XPT2046%20%C2%B7%20ArduinoJson%20v6-00979D)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

## Hardware

| Part | Example | Notes |
| --- | --- | --- |
| MCU | ESP32 dev module | any regular ESP32 variant |
| Display | 2.8" SPI TFT ILI9341 320×240 | other drivers work too, see TFT_eSPI |
| Touch | XPT2046 (usually attached to the TFT module) | CS/IRQ pins in `config.h` |

Example wiring (TFT ILI9341 + XPT2046):

| TFT | ESP32 |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| CS | GPIO 5 |
| DC | GPIO 16 |
| RST | GPIO 17 |
| MOSI | GPIO 23 |
| SCK | GPIO 18 |
| MISO | GPIO 19 |
| LED | 3V3 (or a PWM GPIO) |
| T_CS (touch) | GPIO 21 |
| T_IRQ | GPIO 22 |
| T_CLK / T_DIN / T_DO | same as SCK / MOSI / MISO |

## Setup

1. Install the libraries in the Arduino IDE: **TFT_eSPI**, **XPT2046_Touchscreen**,
   **ArduinoJson (v6)**.
2. Configure the display pins in `Documents/Arduino/libraries/TFT_eSPI/User_Setup.h`
   (enable `#define ILI9341_DRIVER` and set the pins from the table above).
3. Adjust `config.h`:
   - `WIFI_SSID` / `WIFI_PASS`
   - `PC_HOST` = IP of the PC running phone-streamdeck, `PC_PORT` = 8735
   - touch pins and calibration (`TOUCH_MIN_X` …) if touches are offset
4. Flash to the ESP32.
5. Run `Start-StreamDeck.bat` on the PC, then power the ESP32.

## How it works

- On boot the ESP32 fetches `GET /api/config` from the PC and draws the buttons of the
  first page (2×4 grid).
- Touching a button sends `POST /api/press` with `pageId` + `buttonId`.
- The config is reloaded every 30 seconds - new buttons from the editor appear
  automatically.
- The `<` / `>` buttons at the bottom switch pages.

## Monitor widget

A button with the `monitor` action (created in the Phone Stream Deck editor) shows live
PC CPU / RAM / Disk values on the TFT - data is fetched from the deck server every
2 seconds. No extra firmware configuration is needed.

## Limitations

- Emoji icons are not drawn on the TFT (the built-in font has no emoji) - only the
  label and color.
- Touch calibration can differ between TFT modules.
- The firmware has not been compiled/tested on a device by me - there is no physical
  ESP32 on the development machine. The code follows the library APIs mentioned above.

## License

[MIT](LICENSE) © Reffki Andrea Pratama

Bahasa Indonesia: [README.id.md](README.id.md)
