#include "watch_ble.h"

#include <Arduino.h>
#include <BLE.h>

#include "clock.h"
#include "protocol.h"

static BLECharacteristic timeChar;
static BLECharacteristic findPhoneChar;

static void onTimeWrite(BLECharacteristic &c, const BLEConnInfo &conn)
{
  String s = c.getStringValue();
  char *end = nullptr;
  unsigned long epoch = strtoul(s.c_str(), &end, 10);
  if (s.length() == 0 || *end != '\0')
  {
    Serial.printf("時刻の形式が不正なので無視: \"%s\"\n", s.c_str());
    return;
  }
  if (!clockSetEpoch((time_t)epoch))
  {
    Serial.printf("ありえない時刻なので無視: %lu\n", epoch);
    return;
  }
  Serial.printf("時刻を合わせました: %lu\n", epoch);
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

  findPhoneChar = watchService.createCharacteristic(
      FIND_PHONE_CHAR_UUID,
      BLEProperty::Notify,
      BLEPermission::None); // notifyだけのキャラクタリスティックは None にする決まり

  server.start();
  BLE.startAdvertising();
}

void bleNotifyFindPhone()
{
  uint8_t value = 0x01;
  findPhoneChar.notify(&value, 1);
}
