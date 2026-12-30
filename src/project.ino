// ESP32 HUB75 P5 32x64 stopwatch game: tekan 1 = mulai, tekan 2 = berhenti,
// tekan 3 = reset. Menang kalau berhenti di waktu target (diset dari web).
// File ini cuma orkestrasi modul + transisi state machine.

#include <Arduino.h>

#include "buzzer_ctrl.h"
#include "config.h"
#include "debug.h"
#include "dfplayer_ctrl.h"
#include "display_ctrl.h"
#include "pins.h"
#include "state.h"
#include "web_server.h"

namespace
{

  // Fase hasil terakhir yang sudah diproses, biar bunyi WIN/LOSE cuma sekali
  // per ronde, tepat saat layar pindah dari waktu ke WIN/LOSE.
  ResultPhase lastPhase = ResultPhase::TIME;

  void enterStopped()
  {
    lastPhase = ResultPhase::TIME;
    buzzerPlay(BuzzPattern::STOP);
    dfPlayIdleLoop();
  }

  void renderStopped(unsigned long now)
  {
    bool inverted = false;
    const ResultPhase phase = resultPhase(now, inverted);

    if (phase == ResultPhase::TIME)
    {
      displayFrozenTime(runtime.elapsedMs);
      return;
    }

    if (lastPhase == ResultPhase::TIME)
      buzzerPlay(runtime.win ? BuzzPattern::WIN : BuzzPattern::LOSE);
    lastPhase = phase;

    displayResult(runtime.win, inverted);
  }

} // namespace

void setup()
{
  DBG_BEGIN(115200);
  DBG_PRINTLN("SYSTEM BEGIN");
  loadConfig(appConfig);
  triggerInit();
  buzzerInit();
  displayInit();
  dfInit();
  webServerInit();

  dfPlayIdleLoop();
}

void loop()
{
  dfTick();
  buzzerTick();

  const bool trigger = triggerPressed();
  const unsigned long now = millis();

  switch (runtime.state)
  {
  case GameState::IDLE:
    if (trigger)
    {
      // Waktu mulai = tepi tekan tombol, bukan saat debounce selesai.
      gameStart(runtime.btnPressMs);
      dfPlayVoice(DF_VOICE_START);
      buzzerPlay(BuzzPattern::PRESS);
    }
    break;

  case GameState::RUNNING:
    if (trigger)
    {
      gameStop(runtime.btnPressMs);
      enterStopped();
    }
    else if (gameTick(now))
    {
      dfPlayVoice(DF_VOICE_TIME_UP);
      enterStopped();
    }
    break;

  case GameState::STOPPED:
    if (trigger || now - runtime.stoppedAtMs >= AUTO_RESET_MS)
    {
      gameReset();
      if (trigger)
        buzzerPlay(BuzzPattern::PRESS);
      else
        buzzerStop();
    }
    break;
  }

  switch (runtime.state)
  {
  case GameState::IDLE:
    displayIdle();
    break;
  case GameState::RUNNING:
    displayStopwatch(gameElapsedMs(now));
    break;
  case GameState::STOPPED:
    renderStopped(now);
    break;
  }
}
