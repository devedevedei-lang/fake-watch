#include "watch_ble.h"

#include <Arduino.h>
#include <BLE.h>

#include "clock.h"
#include "protocol.h"

static BLECharacteristic timeChar;

static void onTimeWrite(BLECharacteristic &c, const BLEConnInfo &conn)
{
  String s = c.getStringValue();
  time_t epoch = strtoul(s.c_str(), nullptr, 10);
  clockSetEpoch(epoch);
  Serial.printf("時刻を合わせました: %lu\n", (unsigned long)epoch);
}

void bleBegin()
{
  BLE.begin(DEVICE_NAME);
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
  timeChar.onWrite(onTimeWrite);

  server.start();
  BLE.startAdvertising();
}
