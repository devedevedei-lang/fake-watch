#include "button.h"

#include <Arduino.h>

#include "board.h"

// 押した直後は接点がバタついてON/OFFを繰り返すので、この時間変化がなければ確定とみなす
static constexpr unsigned long DEBOUNCE_MS = 30;

static int stableState = HIGH;
static int lastReading = HIGH;
static unsigned long lastChangeMs = 0;

void buttonBegin()
{
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

bool buttonWasPressed()
{
  int reading = digitalRead(BUTTON_PIN);
  unsigned long now = millis();

  if (reading != lastReading)
  {
    lastReading = reading;
    lastChangeMs = now;
  }

  if (now - lastChangeMs >= DEBOUNCE_MS && reading != stableState)
  {
    stableState = reading;
    return stableState == LOW;
  }
  return false;
}
