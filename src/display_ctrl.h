#pragma once

#include <Arduino.h>

void displayInit();

// Layar tunggu: "00:00". Cuma redraw kalau config tampilan berubah.
void displayIdle();

// Stopwatch SS:CC (detik:centidetik). Aman dipanggil tiap loop(): cuma redraw
// kalau angka centidetiknya ganti.
void displayStopwatch(uint32_t elapsedMs);

// Waktu berhenti, diam. Aman dipanggil tiap loop().
void displayFrozenTime(uint32_t elapsedMs);

// WIN / LOSE, diam. inverted = teks gelap di atas kotak berwarna (buat kedip).
// Aman dipanggil tiap loop().
void displayResult(bool win, bool inverted);

void displayApplyBrightness(uint8_t brightness);
