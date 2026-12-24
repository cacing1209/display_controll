#pragma once

#include <Arduino.h>

struct AppConfig {
  uint32_t winTargetMs;      // waktu berhenti yang dianggap menang, kelipatan 10 ms
  uint16_t toleranceMs;      // selisih +/- yang masih dihitung menang
  uint8_t marginTop;
  uint8_t marginBottom;
  uint8_t marginLeft;
  uint8_t marginRight;
  uint8_t dfVolume;          // 0-30
  uint8_t idleTrack;         // nomor track di folder /MP3
  bool idleMusicEnabled;
  uint8_t brightness;        // 0-255, dipetakan ke setBrightness8()
  uint32_t colorIdle;        // 0xRRGGBB, angka di layar tunggu
  uint32_t colorRun;         // 0xRRGGBB, stopwatch jalan dan waktu berhenti
  uint32_t colorWin;         // 0xRRGGBB, tulisan WIN
  uint32_t colorLose;        // 0xRRGGBB, tulisan LOSE
  uint8_t textThickness;     // 1 = normal, 2 = tebal, 3 = ekstra tebal
  bool bgEnabled;            // false = background hitam (panel mati)
  uint32_t colorBg;          // 0xRRGGBB, cuma kepakai kalau bgEnabled
};

extern AppConfig appConfig;

// Target menang dalam format SS:CC. Resolusi 10 ms = satu centidetik, sama
// dengan yang kelihatan di layar. Batas atas = durasi maksimum stopwatch.
constexpr uint32_t TARGET_MIN_MS = 10UL;
constexpr uint32_t TARGET_MAX_MS = 60000UL;
constexpr uint32_t TARGET_DEFAULT_MS = 10000UL;
constexpr uint16_t TOLERANCE_MAX_MS = 1000;
constexpr uint16_t TOLERANCE_DEFAULT_MS = 5;
constexpr uint8_t DF_VOLUME_MAX = 30;
constexpr uint8_t DF_TRACK_MIN = 1;
// Lantai brightness biar display nggak bisa disetel gelap total lewat web.
constexpr uint8_t BRIGHTNESS_MIN = 10;

constexpr uint32_t COLOR_MASK = 0xFFFFFFUL;
// Lantai warna, alasannya sama kayak BRIGHTNESS_MIN: angka nggak boleh bisa
// dibikin hitam (alias hilang) lewat web.
constexpr uint8_t COLOR_MIN_LEVEL = 32;

constexpr uint8_t TEXT_THICKNESS_MIN = 1;
constexpr uint8_t TEXT_THICKNESS_MAX = 3;

// Sengaja nggak kena COLOR_MIN_LEVEL: hitam itu default yang bener buat panel
// LED, bukan salah setting kayak teks hitam.
constexpr uint32_t COLOR_BG_DEFAULT = 0x000000UL;

constexpr uint32_t COLOR_IDLE_DEFAULT = 0x006E82UL;
constexpr uint32_t COLOR_RUN_DEFAULT = 0xFFAA00UL;
constexpr uint32_t COLOR_WIN_DEFAULT = 0x00FF40UL;
constexpr uint32_t COLOR_LOSE_DEFAULT = 0xFF1E00UL;

// Password WPA2 = satu-satunya auth halaman settings, minimal 8 karakter.
// Ganti sebelum dipakai di lapangan.
constexpr char AP_SSID_PREFIX[] = "P5-TIMER";
constexpr char AP_PASSWORD[] = "@Quantum2022";

// SSID lengkap = prefix + ID chip, biar beberapa unit di satu lokasi nggak
// tabrakan. Isinya sama tiap boot, jadi aman dipakai jadi nama tetap.
const char *apSsid();

void loadConfig(AppConfig &cfg);
void saveConfig(const AppConfig &cfg);

// Paksa semua field ke rentang aman. Return true kalau ada yang diubah.
bool clampConfig(AppConfig &cfg);
