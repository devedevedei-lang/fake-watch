#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BLE.h>
#include <time.h>
#include <Wire.h>

// put function declarations here:
// int myFunction(int, int);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

const BLEUUID WATCH_SERVICE_UUID("8f1d0000-6b2a-4c4e-9a2e-3f5a1c2b7d10");
const BLEUUID TIME_CHAR_UUID("8f1d0001-6b2a-4c4e-9a2e-3f5a1c2b7d10");

BLECharacteristic timeChar;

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

  BLEService watchService = server.createService(WATCH_SERVICE_UUID);
  timeChar = watchService.createCharacteristic(
      TIME_CHAR_UUID,
      BLEProperty::Read | BLEProperty::Write,
      BLEPermission::ReadWriteOpen);

  timeChar.onWrite([](BLECharacteristic &c, const BLEConnInfo &conn)
                   {
  String s = c.getStringValue();
  time_t epoch = strtoul(s.c_str(), nullptr, 10);
  struct timeval tv = { .tv_sec = epoch, .tv_usec = 0 };
  settimeofday(&tv, nullptr);
  Serial.printf("時刻を合わせました: %lu\n", (unsigned long)epoch); });

  server.start();
  BLE.startAdvertising();

  setenv("TZ", "JST-9", 1);
  tzset();
}

void loop()
{
  time_t now = time(nullptr);
  struct tm t;
  localtime_r(&now, &t);

  char buf[9];
  strftime(buf, sizeof(buf), "%H:%M:%S", &t);

  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(16, 24);
  display.println(buf);
  display.display();

  delay(200);
}

// put function definitions here:
// int myFunction(int x, int y) {
//   return x + y;
// }