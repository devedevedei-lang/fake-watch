// アプリとの約束（BLEの名前とUUID）。READMEの表と同じ内容にしておくこと。
#pragma once

#include <BLE.h>

// アドバタイズで名乗る名前
inline const char *DEVICE_NAME = "FakeWatch";

// 時計サービス（独自）
inline const BLEUUID WATCH_SERVICE_UUID("8f1d0000-6b2a-4c4e-9a2e-3f5a1c2b7d10");

// 時刻：read / write。中身はUNIX時間（10進数の文字列、暫定）
inline const BLEUUID TIME_CHAR_UUID("8f1d0001-6b2a-4c4e-9a2e-3f5a1c2b7d10");

// 携帯探索：notify。時計のボタンが押されたら 0x01 を1バイト送る
inline const BLEUUID FIND_PHONE_CHAR_UUID("8f1d0002-6b2a-4c4e-9a2e-3f5a1c2b7d10");
