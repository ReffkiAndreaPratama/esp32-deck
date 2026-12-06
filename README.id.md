# ESP32 Hardware Deck

Stream deck fisik: layar TFT sentuh di ESP32 menampilkan tombol-tombol dari
[Phone Stream Deck](https://github.com/ReffkiAndreaPratama/phone-streamdeck)
di PC, dan menekan layar menjalankan aksi yang sama seperti menekan di HP.

```
ESP32 + TFT sentuh ──Wi-Fi──► PC (phone-streamdeck :8735) ──► aksi PC
```

![Platform: ESP32](https://img.shields.io/badge/platform-ESP32-E7352C)
![Arduino: TFT_eSPI · XPT2046 · ArduinoJson](https://img.shields.io/badge/libraries-TFT__eSPI%20%C2%B7%20XPT2046%20%C2%B7%20ArduinoJson%20v6-00979D)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

## Hardware

| Bagian | Contoh | Catatan |
| --- | --- | --- |
| MCU | ESP32 dev module | semua varian ESP32 biasa |
| Layar | TFT SPI 2.8" ILI9341 320×240 | driver lain juga bisa, lihat TFT_eSPI |
| Sentuh | XPT2046 (biasanya menempel di modul TFT) | pin CS/IRQ di `config.h` |

Wiring contoh (TFT ILI9341 + XPT2046):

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
| LED | 3V3 (atau GPIO PWM) |
| T_CS (sentuh) | GPIO 21 |
| T_IRQ | GPIO 22 |
| T_CLK / T_DIN / T_DO | sama dengan SCK / MOSI / MISO |

## Setup

1. Pasang library di Arduino IDE: **TFT_eSPI**, **XPT2046_Touchscreen**, **ArduinoJson (v6)**.
2. Atur pin layar di `Documents/Arduino/libraries/TFT_eSPI/User_Setup.h`
   (aktifkan `#define ILI9341_DRIVER` dan isi pin sesuai tabel di atas).
3. Sesuaikan `config.h`:
   - `WIFI_SSID` / `WIFI_PASS`
   - `PC_HOST` = IP PC yang menjalankan phone-streamdeck, `PC_PORT` = 8735
   - pin sentuh & kalibrasi (`TOUCH_MIN_X` …) jika sentuhan bergeser
4. Flash ke ESP32.
5. Jalankan `Start-StreamDeck.bat` di PC, lalu nyalakan ESP32.

## Cara kerja

- Saat menyala, ESP32 membaca `GET /api/config` dari PC dan menggambar tombol
  halaman pertama (grid 2×4).
- Menyentuh tombol mengirim `POST /api/press` dengan `pageId` + `buttonId`.
- Config dimuat ulang tiap 30 detik - tombol baru dari editor ikut muncul.
- Tombol `<` / `>` di bawah berpindah halaman.

## Widget monitor

Tombol dengan aksi `monitor` (dibuat di editor Phone Stream Deck) menampilkan
CPU / RAM / Disk PC secara live di layar TFT - data diambil dari server deck
setiap 2 detik. Tidak perlu konfigurasi tambahan di firmware.

## Batasan

- Ikon emoji tidak digambar di TFT (font bawaan tidak punya emoji) - hanya label & warna.
- Penyesuaian sentuh (kalibrasi) bisa berbeda per modul TFT.
- Firmware ini belum dikompilasi/diuji di perangkat oleh saya - tanpa ESP32 fisik
  di mesin pengembangan. Kode mengikuti API library yang disebut di atas.

## Lisensi

[MIT](LICENSE) © Reffki Andrea Pratama

English: [README.md](README.md)
