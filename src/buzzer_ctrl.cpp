#include "buzzer_ctrl.h"

#include "pins.h"

namespace {

struct BuzzStep {
  bool on;
  uint16_t durMs;
};

struct Pattern {
  const BuzzStep *steps;
  uint8_t stepCount;
  uint8_t repeats;  // berapa kali urutan steps diulang
};

// Driver S8050 NPN: base HIGH bikin transistor nyala, jadi aktif HIGH. Kalau
// modul buzzer-nya ternyata aktif LOW, tinggal balik dua konstanta ini.
constexpr uint8_t kBuzzOn = HIGH;
constexpr uint8_t kBuzzOff = LOW;

// Nada nggak bisa dibedain, jadi tiap event dibedain lewat pola durasi.
constexpr BuzzStep kPress[] = {{true, 200}};
constexpr BuzzStep kStop[] = {{true, 2000}};
// 24 x 0,5 detik = 12 detik, selama WIN berkedip.
constexpr BuzzStep kWin[] = {{true, 250}, {false, 250}};
constexpr BuzzStep kLose[] = {{true, 1000}, {false, 1000}};

constexpr Pattern kPatterns[] = {
    {kPress, sizeof(kPress) / sizeof(kPress[0]), 1},  // PRESS
    {kStop, sizeof(kStop) / sizeof(kStop[0]), 1},     // STOP
    {kWin, sizeof(kWin) / sizeof(kWin[0]), 24},       // WIN
    {kLose, sizeof(kLose) / sizeof(kLose[0]), 3},     // LOSE
};

const Pattern *active = nullptr;
uint8_t stepIndex = 0;
uint8_t repeatsLeft = 0;
unsigned long stepUntilMs = 0;

void applyStep() {
  const BuzzStep &s = active->steps[stepIndex];
  digitalWrite(PIN_BUZZER, s.on ? kBuzzOn : kBuzzOff);
  stepUntilMs = millis() + s.durMs;
}

}  // namespace

void buzzerInit() {
  pinMode(PIN_BUZZER, OUTPUT);
  buzzerStop();
}

void buzzerPlay(BuzzPattern pattern) {
  active = &kPatterns[static_cast<uint8_t>(pattern)];
  stepIndex = 0;
  repeatsLeft = active->repeats;
  applyStep();
}

void buzzerStop() {
  active = nullptr;
  stepIndex = 0;
  repeatsLeft = 0;
  digitalWrite(PIN_BUZZER, kBuzzOff);
}

void buzzerTick() {
  if (active == nullptr) return;
  if (static_cast<long>(millis() - stepUntilMs) < 0) return;

  if (++stepIndex >= active->stepCount) {
    if (--repeatsLeft == 0) {
      buzzerStop();
      return;
    }
    stepIndex = 0;
  }

  applyStep();
}
