#include <Arduino.h>
#include <Wire.h>

#include "board.h"
#include "button.h"
#include "clock.h"
#include "display.h"
// #include "i2c_scan.h"
#include "watch_ble.h"

void setup()
{
  Serial.begin(115200);
  delay(1000);

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  clockBegin();
  displayBegin();
  displayShowSplash();
  buttonBegin();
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

  delay(20);
}
