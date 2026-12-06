// Konfigurasi ESP32 Hardware Deck - sesuaikan dengan jaringan & perangkatmu
#pragma once

// ---------- Wi-Fi ----------
#define WIFI_SSID "ISI_SSID_WIFI"
#define WIFI_PASS "ISI_PASSWORD_WIFI"

// ---------- Server Phone Stream Deck (PC) ----------
#define PC_HOST "192.168.1.36"
#define PC_PORT 8735

// ---------- Layar & sentuh ----------
// Pin layar TFT diatur lewat library TFT_eSPI:
//   Libraries/TFT_eSPI/User_Setup.h -> pilih driver (mis. ILI9341_DRIVER) + pin.
// Pin sentuh XPT2046 di bawah ini:
#define TOUCH_CS  21
#define TOUCH_IRQ 22

// Kalibrasi sentuh (kalau sentuhan tidak pas, lihat nilai mentah di Serial):
#define TOUCH_MIN_X 300
#define TOUCH_MAX_X 3800
#define TOUCH_MIN_Y 300
#define TOUCH_MAX_Y 3800
#define TOUCH_MIN_PRESSURE 10

// Maksimal tombol yang ditampilkan (grid 2 kolom x 4 baris)
#define MAX_BUTTONS 8
