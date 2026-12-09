#include "display.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#include "board.h"

static Adafruit_SSD1306 oled(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);
static bool ready = false;

bool displayBegin()
{
  if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR))
  {
    Serial.println("OLEDの初期化に失敗");
    return false;
  }
  oled.setTextColor(SSD1306_WHITE);
  ready = true;
  return true;
}

void displayShowSplash()
{
  if (!ready)
    return;
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(0, 0);
  oled.println("FakeWatch");
  oled.display();
}

void displayShowTime(const char *text)
{
  if (!ready)
    return;
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(16, 24);
  oled.println(text);
  oled.display();
}
