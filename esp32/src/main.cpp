#include <Arduino.h>
#include <BLE.h>

// put function declarations here:
// int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  BLE.begin("FakeWatch");
  BLEServer server = BLE.createServer();

  server.onConnect([](BLEServer &s, const BLEConnInfo &conn) {
    Serial.println("接続されました");
  });
  server.onDisconnect([](BLEServer &s, const BLEConnInfo &conn, uint8_t reason) {
    Serial.printf("切断されました reason=0x%02X\n", reason);
  });

  server.start();
  BLE.startAdvertising();
}

void loop() {
  // put your main code here, to run repeatedly:
  // Serial.println("hello world");
  delay(1000);
}

// put function definitions here:
// int myFunction(int x, int y) {
//   return x + y;
// }