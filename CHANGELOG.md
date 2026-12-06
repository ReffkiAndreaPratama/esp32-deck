# Changelog

All notable changes to the ESP32 Hardware Deck are documented here.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
and this project uses [Semantic Versioning](https://semver.org/).

## 1.0.2 - 2026-12-06

### Fixed

- CI pins the ESP32 core to 2.0.17, the version TFT_eSPI 2.5.43 compiles
  against (core 4.x removed `VSPI_HOST`).

## 1.0.1 - 2026-12-06

### Fixed

- CI now copies `config.h` into the sketch folder before compiling, so the
  arduino-cli build can find the configuration header.

## 1.0.0 - 2026-12-06

First public release.

### Added

- Stream deck firmware: draws buttons from Phone Stream Deck on a touch TFT,
  sends button presses back over Wi-Fi, and switches pages.
- Live CPU / RAM / Disk monitor widget refreshed every 2 seconds.
- Touch calibration and screen/touch pins in `config.h`.
- CI build check with arduino-cli (ESP32 core, TFT_eSPI, XPT2046_Touchscreen,
  ArduinoJson v6).
- English and Indonesian documentation.
