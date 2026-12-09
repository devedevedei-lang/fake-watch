#pragma once

#include <BLE.h>

inline const char *DEVICE_NAME = "FakeWatch";

// 時計サービス（独自）
inline const BLEUUID WATCH_SERVICE_UUID("8f1d0000-6b2a-4c4e-9a2e-3f5a1c2b7d10");

// 時刻：read / write。中身はUNIX時間（10進数の文字列、暫定）
inline const BLEUUID TIME_CHAR_UUID("8f1d0001-6b2a-4c4e-9a2e-3f5a1c2b7d10");

// 携帯探索：notify。時計のボタンが押されたら 0x01 を1バイト送る
inline const BLEUUID FIND_PHONE_CHAR_UUID("8f1d0002-6b2a-4c4e-9a2e-3f5a1c2b7d10");

// 時計を探す：write。0x01 で鳴らし始める、0x00 で止める（1バイト）
inline const BLEUUID FIND_WATCH_CHAR_UUID("8f1d0003-6b2a-4c4e-9a2e-3f5a1c2b7d10");
constexpr uint8_t FIND_WATCH_STOP = 0x00;
constexpr uint8_t FIND_WATCH_START = 0x01;
