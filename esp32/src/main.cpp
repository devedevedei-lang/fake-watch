#include <Arduino.h>
#include <Wire.h>

#include "board.h"
#include "button.h"
#include "buzzer.h"
#include "clock.h"
#include "display.h"
// #include "i2c_scan.h"
#include "protocol.h"
#include "watch_ble.h"

static constexpr unsigned long FIND_WATCH_RING_MS = 5000;

void setup()
{
  Serial.begin(115200);
  delay(1000);

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  clockBegin();
  displayBegin();
  displayShowSplash();
  buttonBegin();
  buzzerBegin();
  bleBegin();
}

void loop()
{
  static char last[9] = "";
  char buf[9];
  clockFormatTime(buf, sizeof(buf));
  if (strcmp(buf, last) != 0)
  {
    displayShowTime(buf);
    strcpy(last, buf);
  }
  if (buttonWasPressed())
  {
    Serial.println("ボタン: 携帯探索を送信");
    bleNotifyFindPhone();
  }

  switch (bleTakeFindWatchRequest())
  {
  case FIND_WATCH_START:
    Serial.println("時計を探す：鳴らします");
    buzzerStart(FIND_WATCH_RING_MS);
    break;
  case FIND_WATCH_STOP:
    Serial.println("時計を探す：止めます");
    buzzerStop();
    break;
  }
  buzzerUpdate();

  delay(20);
}
