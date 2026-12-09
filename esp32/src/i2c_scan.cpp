#include "i2c_scan.h"

#include <Arduino.h>
#include <Wire.h>

void i2cScan()
{
  Serial.println("I2Cスキャン開始");
  for (uint8_t addr = 1; addr < 127; addr++)
  {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0)
    {
      Serial.printf("見つかった: 0x%02X\n", addr);
    }
  }
  Serial.println("I2Cスキャン終了");
}
