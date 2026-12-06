// ============================================================
//  ESP32 Hardware Deck
//  Stream deck fisik: layar TFT sentuh menampilkan tombol dari
//  Phone Stream Deck (server di PC), tekan tombol -> aksi jalan.
//
//  Library (Arduino IDE > Library Manager):
//    - TFT_eSPI            (atur pin layar di User_Setup.h)
//    - XPT2046_Touchscreen  (sentuh)
//    - ArduinoJson v6
//
//  Board: ESP32 dev module. Lihat README.md untuk wiring.
// ============================================================

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include "config.h"

TFT_eSPI tft = TFT_eSPI();
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);

struct DeckButton {
  String id;
  String label;
  uint16_t color;
};

DeckButton buttons[MAX_BUTTONS];
int buttonCount = 0;

String pageId = "";
int pageIndex = 0;
int pageCount = 0;
unsigned long lastTouchAt = 0;
unsigned long lastConfigAt = 0;

// ---------------------------------------------------------- util
uint16_t hexTo565(const String &hex) {
  long value = strtol(hex.c_str() + (hex.startsWith("#") ? 1 : 0), nullptr, 16);
  int r = (value >> 16) & 0xFF;
  int g = (value >> 8) & 0xFF;
  int b = value & 0xFF;
  return tft.color565(r, g, b);
}

void drawCentered(const String &text, int cx, int cy, uint16_t color, int font) {
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(color);
  tft.setTextFont(font);
  tft.drawString(text, cx, cy);
}

// ---------------------------------------------------------- layar
void drawDeck() {
  tft.fillScreen(TFT_BLACK);

  // judul
  tft.fillRect(0, 0, tft.width(), 26, TFT_DARKGREY);
  drawCentered("DECK/HP", tft.width() / 2, 13, TFT_WHITE, 2);

  int top = 30;
  int navH = 26;
  int areaH = tft.height() - top - navH - 4;
  int cellW = tft.width() / 2;
  int cellH = areaH / 4;

  for (int i = 0; i < buttonCount && i < MAX_BUTTONS; i++) {
    int col = i % 2;
    int row = i / 2;
    int x = col * cellW + 4;
    int y = top + row * cellH + 4;
    int w = cellW - 8;
    int h = cellH - 8;

    tft.fillRoundRect(x, y, w, h, 8, buttons[i].color);
    tft.drawRoundRect(x, y, w, h, 8, TFT_BLACK);

    // label (maks 2 baris sederhana: potong jika panjang)
    String label = buttons[i].label;
    if (label.length() > 16) label = label.substring(0, 15) + "…";
    drawCentered(label, x + w / 2, y + h / 2, TFT_WHITE, 2);
  }

  // navigasi halaman
  int navY = tft.height() - navH;
  tft.fillRect(0, navY, tft.width(), navH, TFT_DARKGREY);
  if (pageCount > 1) {
    drawCentered("<", 20, navY + navH / 2, TFT_WHITE, 2);
    drawCentered(String(pageIndex + 1) + "/" + String(pageCount), tft.width() / 2, navY + navH / 2, TFT_WHITE, 2);
    drawCentered(">", tft.width() - 20, navY + navH / 2, TFT_WHITE, 2);
  } else {
    drawCentered("satu halaman", tft.width() / 2, navY + navH / 2, TFT_WHITE, 2);
  }
}

// ---------------------------------------------------------- wifi & config
bool connectWifi() {
  if (WiFi.status() == WL_CONNECTED) return true;

  tft.fillScreen(TFT_BLACK);
  drawCentered("Menghubungkan Wi-Fi…", tft.width() / 2, tft.height() / 2 - 10, TFT_WHITE, 2);
  drawCentered(WIFI_SSID, tft.width() / 2, tft.height() / 2 + 14, TFT_CYAN, 2);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(250);
  }
  if (WiFi.status() != WL_CONNECTED) {
    drawCentered("Wi-Fi gagal - coba lagi…", tft.width() / 2, tft.height() / 2 + 44, TFT_RED, 2);
    delay(1500);
    return false;
  }
  return true;
}

bool fetchConfig() {
  if (!connectWifi()) return false;

  HTTPClient http;
  String url = "http://" + String(PC_HOST) + ":" + String(PC_PORT) + "/api/config";
  http.begin(url);
  http.setTimeout(5000);
  int code = http.GET();
  if (code != 200) {
    http.end();
    return false;
  }

  DynamicJsonDocument doc(32768);
  DeserializationError err = deserializeJson(doc, http.getString());
  http.end();
  if (err) return false;

  JsonArray pages = doc["pages"].as<JsonArray>();
  pageCount = pages.size();
  if (pageCount == 0) return false;
  if (pageIndex >= pageCount) pageIndex = 0;

  JsonObject page = pages[pageIndex].as<JsonObject>();
  pageId = page["id"].as<String>();

  buttonCount = 0;
  for (JsonObject b : page["buttons"].as<JsonArray>()) {
    if (buttonCount >= MAX_BUTTONS) break;
    buttons[buttonCount].id = b["id"].as<String>();
    buttons[buttonCount].label = b["label"].as<String>();
    String color = b["color"].as<String>();
    buttons[buttonCount].color = color.length() ? hexTo565(color) : TFT_BLUE;
    buttonCount++;
  }
  lastConfigAt = millis();
  drawDeck();
  return true;
}

// ---------------------------------------------------------- kirim tekan
bool sendPress(const String &buttonId) {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  String url = "http://" + String(PC_HOST) + ":" + String(PC_PORT) + "/api/press";
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  String body = "{\"pageId\":\"" + pageId + "\",\"buttonId\":\"" + buttonId + "\"}";
  int code = http.POST(body);
  http.end();
  return code == 200;
}

void flashButton(int index, bool ok) {
  int top = 30;
  int navH = 26;
  int areaH = tft.height() - top - navH - 4;
  int cellW = tft.width() / 2;
  int cellH = areaH / 4;
  int col = index % 2;
  int row = index / 2;
  int x = col * cellW + 4;
  int y = top + row * cellH + 4;
  int w = cellW - 8;
  int h = cellH - 8;

  tft.drawRoundRect(x - 2, y - 2, w + 4, h + 4, 10, ok ? TFT_GREEN : TFT_RED);
  delay(120);
  tft.drawRoundRect(x - 2, y - 2, w + 4, h + 4, 10, TFT_BLACK);
}

// ---------------------------------------------------------- sentuh
int touchToButton(TS_Point p) {
  if (p.z < TOUCH_MIN_PRESSURE) return -1;

  long x = map(p.x, TOUCH_MIN_X, TOUCH_MAX_X, 0, tft.width());
  long y = map(p.y, TOUCH_MIN_Y, TOUCH_MAX_Y, 0, tft.height());
  x = constrain(x, 0, tft.width() - 1);
  y = constrain(y, 0, tft.height() - 1);

  int navY = tft.height() - 26;
  if (y >= navY) {
    if (x < 40 && pageIndex > 0) { pageIndex--; fetchConfig(); }
    else if (x > tft.width() - 40 && pageIndex < pageCount - 1) { pageIndex++; fetchConfig(); }
    return -1;
  }

  int top = 30;
  int areaH = tft.height() - top - 26 - 4;
  int cellW = tft.width() / 2;
  int cellH = areaH / 4;
  int col = x / cellW;
  int row = (y - top) / cellH;
  int index = row * 2 + col;
  if (index < 0 || index >= buttonCount) return -1;
  return index;
}

// ---------------------------------------------------------- main
void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(1);  // landscape 320x240
  tft.fillScreen(TFT_BLACK);

  ts.begin();
  ts.setRotation(1);

  fetchConfig();
}

void loop() {
  // muat ulang config tiap 30 detik (tombol baru dari editor ikut muncul)
  if (millis() - lastConfigAt > 30000) {
    fetchConfig();
  }

  if (ts.touched() && millis() - lastTouchAt > 350) {
    TS_Point p = ts.getPoint();
    int index = touchToButton(p);
    if (index >= 0) {
      lastTouchAt = millis();
      bool ok = sendPress(buttons[index].id);
      flashButton(index, ok);
    }
  }
  delay(20);
}
