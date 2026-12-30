#include "state.h"

#include "config.h"
#include "debug.h"
#include "pins.h"

RuntimeState runtime;

void triggerInit()
{
  pinMode(PIN_TRIGGER_BTN, INPUT_PULLUP);
  runtime.btnLastReading = HIGH;
  runtime.btnStableReading = HIGH;
  runtime.btnLastDebounceMs = millis();

  // Kalau di sini sudah 0, tombol nyangkut ke gnd atau kabelnya salah pin,
  // bukan soal debounce.
  DBG_PRINTF("[btn] GPIO%u level awal=%d (harusnya 1)\n", PIN_TRIGGER_BTN,
             digitalRead(PIN_TRIGGER_BTN));
}

bool triggerPressed()
{
  // Tombol aktif LOW, jadi level HIGH = lepas.
  const bool level = (digitalRead(PIN_TRIGGER_BTN) == HIGH);

  if (level != runtime.btnLastReading)
  {
    // Cuma pas berubah: kalau tiap loop, serial kebanjiran dan malah ganggu
    // timing.
    DBG_PRINTF("[btn] level=%d\n", level);
    runtime.btnLastReading = level;
    runtime.btnLastDebounceMs = millis();
    return false;
  }

  if (millis() - runtime.btnLastDebounceMs <= BTN_DEBOUNCE_MS)
    return false;
  if (level == runtime.btnStableReading)
    return false;

  runtime.btnStableReading = level;
  DBG_PRINTF("[btn] stabil: %s\n", level ? "lepas" : "TEKAN");
  if (level)
    return false;

  // Perubahan level terakhir sebelum stabil = tepi tekan yang sebenarnya.
  runtime.btnPressMs = runtime.btnLastDebounceMs;
  return true;
}

void gameStart(unsigned long atMs)
{
  runtime.state = GameState::RUNNING;
  runtime.startMs = atMs;
  runtime.elapsedMs = 0;
  runtime.win = false;
  runtime.targetMs = appConfig.winTargetMs;
  runtime.toleranceMs = appConfig.toleranceMs;
}

void gameStop(unsigned long atMs)
{
  const long delta = static_cast<long>(atMs - runtime.startMs);
  uint32_t elapsed = delta < 0 ? 0 : static_cast<uint32_t>(delta);
  if (elapsed > GAME_MAX_MS)
    elapsed = GAME_MAX_MS;

  runtime.elapsedMs = elapsed;
  runtime.state = GameState::STOPPED;
  runtime.stoppedAtMs = millis();

  // Dinilai pada milidetik asli, bukan angka layar (centidetik): berhenti di
  // 9,997 s harus menang di target 10,00 s. Kalau menang, waktu dipaku ke
  // target biar layar nampilin target persis, bukan 09:99.
  const uint32_t lo = runtime.targetMs > runtime.toleranceMs
                          ? runtime.targetMs - runtime.toleranceMs
                          : 0;
  const uint32_t hi = runtime.targetMs + runtime.toleranceMs;
  const bool hit = (elapsed >= lo && elapsed <= hi);
  if (hit)
    runtime.elapsedMs = runtime.targetMs;

  runtime.win = hit;
#ifdef TEST_INVERT_RESULT
  // Cuma buat ngetes animasi WIN tanpa harus pas target. Matiin di platformio.ini.
  // Sengaja setelah paku waktu: layar tetap nampilin waktu asli kalau meleset.
  runtime.win = !runtime.win;
#endif

  DBG_PRINTF("[game] stop %lu ms (target=%lu tol=%u) -> %s\n",
             static_cast<unsigned long>(elapsed),
             static_cast<unsigned long>(runtime.targetMs), runtime.toleranceMs,
             runtime.win ? "WIN" : "LOSE");
}

bool gameTick(unsigned long now)
{
  if (runtime.state != GameState::RUNNING)
    return false;
  if (now - runtime.startMs < GAME_MAX_MS)
    return false;

  gameStop(runtime.startMs + GAME_MAX_MS);
  return true;
}

void gameReset()
{
  runtime.state = GameState::IDLE;
  runtime.elapsedMs = 0;
  runtime.win = false;
}

uint32_t gameElapsedMs(unsigned long now)
{
  const uint32_t elapsed = now - runtime.startMs;
  return elapsed > GAME_MAX_MS ? GAME_MAX_MS : elapsed;
}

ResultPhase resultPhase(unsigned long now, bool &inverted)
{
  inverted = false;

  const unsigned long sinceStop = now - runtime.stoppedAtMs;
  if (sinceStop < RESULT_TIME_MS)
    return ResultPhase::TIME;

  const unsigned long step = (sinceStop - RESULT_TIME_MS) / RESULT_FLASH_STEP_MS;
  if (step >= RESULT_FLASH_STEPS)
    return ResultPhase::FINAL;

  // Fase pertama inverse biar kedipnya langsung kelihatan beda dari waktu.
  inverted = (step % 2 == 0);
  return ResultPhase::FLASH;
}
