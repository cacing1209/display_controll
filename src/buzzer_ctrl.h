#pragma once

#include <Arduino.h>

// Dijalanin non-blocking dari buzzerTick(), jadi stopwatch dan refresh panel
// nggak ketahan pas buzzer bunyi.
enum class BuzzPattern : uint8_t {
  PRESS,  // tombol ditekan buat mulai / reset: 1 beep pendek
  STOP,   // stopwatch berhenti: 1 beep panjang (2 detik)
  WIN,    // menang: beep cepat berulang
  LOSE,   // kalah: 3 beep panjang
};

void buzzerInit();

// Pola baru langsung motong pola yang lagi jalan.
void buzzerPlay(BuzzPattern pattern);

void buzzerStop();

// Wajib dipanggil tiap iterasi loop().
void buzzerTick();
