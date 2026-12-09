#include "buzzer.h"

#include <Arduino.h>

#include "board.h"

static constexpr unsigned int TONE_HZ = 2000;
static constexpr unsigned long BEEP_ON_MS = 150;
static constexpr unsigned long BEEP_OFF_MS = 150;

static bool ringing = false;
static bool toneOn = false;
static unsigned long startedMs = 0;
static unsigned long durationMs = 0;
static unsigned long lastToggleMs = 0;

void buzzerBegin()
{
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);
}

void buzzerStart(unsigned long duration)
{
  ringing = true;
  startedMs = millis();
  durationMs = duration;
  lastToggleMs = startedMs;
  toneOn = true;
  tone(BUZZER_PIN, TONE_HZ);
}

void buzzerStop()
{
  ringing = false;
  toneOn = false;
  noTone(BUZZER_PIN);
}

void buzzerUpdate()
{
  if (!ringing)
    return;

  unsigned long now = millis();
  if (now - startedMs >= durationMs)
  {
    buzzerStop();
    return;
  }

  unsigned long interval = toneOn ? BEEP_ON_MS : BEEP_OFF_MS;
  if (now - lastToggleMs >= interval)
  {
    lastToggleMs = now;
    toneOn = !toneOn;
    if (toneOn)
      tone(BUZZER_PIN, TONE_HZ);
    else
      noTone(BUZZER_PIN);
  }
}
