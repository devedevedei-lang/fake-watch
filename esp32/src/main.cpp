#include <Arduino.h>
#include <BLE.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// put function declarations here:
// int myFunction(int, int);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(1000);
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println("OLEDの初期化に失敗");
  }
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("FakeWatch");
  display.display();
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

  BLE.begin("FakeWatch");
  BLEServer server = BLE.createServer();

  server.onConnect([](BLEServer &s, const BLEConnInfo &conn)
                   { Serial.println("接続されました"); });
  server.onDisconnect([](BLEServer &s, const BLEConnInfo &conn, uint8_t reason)
                      { Serial.printf("切断されました reason=0x%02X\n", reason); });

  server.start();
  BLE.startAdvertising();
}

void loop()
{
  // put your main code here, to run repeatedly:
  // Serial.println("hello world");
  delay(1000);
}

// put function definitions here:
// int myFunction(int x, int y) {
//   return x + y;
// }