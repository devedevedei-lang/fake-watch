#include "watch_ble.h"

#include <Arduino.h>
#include <BLE.h>

#include "clock.h"
#include "protocol.h"

static BLECharacteristic timeChar;
static BLECharacteristic findPhoneChar;
static BLECharacteristic findWatchChar;

// BLEのコールバックはBluetoothの裏の仕組みの上で動くので、ここでブザーを直接鳴らさない。
// 受け取った値を置いておき、loop() が取りに来る（-1 = 何も来ていない）
static volatile int findWatchRequest = -1;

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

static void onFindWatchWrite(BLECharacteristic &c, const BLEConnInfo &conn)
{
  String s = c.getStringValue();
  if (s.length() != 1)
  {
    Serial.printf("時計を探す：長さが不正なので無視（%u バイト）\n", s.length());
    return;
  }
  uint8_t value = (uint8_t)s[0];
  if (value != FIND_WATCH_START && value != FIND_WATCH_STOP)
  {
    Serial.printf("時計を探す：不明な値なので無視 0x%02X\n", value);
    return;
  }
  findWatchRequest = value;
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

  findWatchChar = watchService.createCharacteristic(
      FIND_WATCH_CHAR_UUID,
      BLEProperty::Write,
      BLEPermission::WriteOpen);
  findWatchChar.onWrite(onFindWatchWrite);

  server.start();
  BLE.startAdvertising();
}

void bleNotifyFindPhone()
{
  uint8_t value = 0x01;
  findPhoneChar.notify(&value, 1);
}

int bleTakeFindWatchRequest()
{
  int request = findWatchRequest;
  findWatchRequest = -1;
  return request;
}
