#include <Arduino.h>
#include <BLE.h>

// put function declarations here:
// int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  BLE.begin("FakeWatch");
  BLEServer server = BLE.createServer();
  server.start();
  BLE.startAdvertising();
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("hello world");
  delay(1000);
}

// put function definitions here:
// int myFunction(int x, int y) {
//   return x + y;
// }