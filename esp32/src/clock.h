// 時計：タイムゾーン、時刻の設定、表示用の文字への変換
#pragma once

#include <stddef.h>
#include <time.h>

void clockBegin();

bool clockSetEpoch(time_t epoch);

void clockFormatTime(char *buf, size_t len);
