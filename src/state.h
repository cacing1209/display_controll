#pragma once

#include <Arduino.h>

enum class GameState : uint8_t { IDLE, RUNNING, STOPPED };

// Urutan layar hasil setelah stopwatch berhenti.
enum class ResultPhase : uint8_t {
  TIME,   // waktu berhenti ditahan dulu
  FLASH,  // WIN/LOSE berkedip normal <-> inverse
  FINAL   // WIN/LOSE diam sampai reset
};

struct RuntimeState {
  GameState state = GameState::IDLE;
  unsigned long startMs = 0;      // titik awal stopwatch (tepi tekan tombol)
  unsigned long stoppedAtMs = 0;  // kapan state masuk STOPPED, buat jadwal hasil
  uint32_t elapsedMs = 0;         // waktu berhenti, sudah di-clamp ke GAME_MAX_MS
  // Target & toleransi di-snapshot pas start, jadi ubah setting dari web di
  // tengah ronde nggak ngubah aturan ronde yang lagi jalan.
  uint32_t targetMs = 0;
  uint16_t toleranceMs = 0;
  bool win = false;

  bool btnLastReading = HIGH;
  unsigned long btnLastDebounceMs = 0;
  bool btnStableReading = HIGH;  // level stabil terakhir, pembanding debounce
  unsigned long btnPressMs = 0;  // waktu tepi turun tombol dari trigger terakhir
};

extern RuntimeState runtime;

constexpr unsigned long BTN_DEBOUNCE_MS = 50;

// Stopwatch jalan 0 .. 1 menit, lewat itu berhenti sendiri dan dihitung hasilnya.
constexpr uint32_t GAME_MAX_MS = 60000UL;

constexpr unsigned long RESULT_TIME_MS = 5000;        // waktu ditahan sebelum WIN/LOSE
constexpr unsigned long RESULT_FLASH_STEP_MS = 1000;  // lama satu fase kedip
constexpr unsigned long RESULT_FLASH_STEPS = 12;      // jumlah fase kedip
constexpr unsigned long AUTO_RESET_MS = 60000;        // balik IDLE sendiri dari saat berhenti

void triggerInit();
// true sekali tiap transisi HIGH->LOW yang sudah stabil. Waktu tepi turunnya
// ada di runtime.btnPressMs: debounce nahan konfirmasi ~50 ms, dan stopwatch
// harus ngukur dari tepi itu, bukan dari saat konfirmasi.
bool triggerPressed();

void gameStart(unsigned long atMs);
void gameStop(unsigned long atMs);
// true tepat sekali saat stopwatch kena batas GAME_MAX_MS dan berhenti sendiri.
bool gameTick(unsigned long now);
void gameReset();

uint32_t gameElapsedMs(unsigned long now);
// inverted cuma bermakna di fase FLASH.
ResultPhase resultPhase(unsigned long now, bool &inverted);
