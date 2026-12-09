// パッシブブザー：止まらずに（delayを使わずに）ピピッと鳴らし続ける
#pragma once

void buzzerBegin();

// 鳴らし始める。durationMs たったら自動で止まる
void buzzerStart(unsigned long durationMs);

void buzzerStop();

// loop() で毎回呼ぶ。ピッ・休み の切り替えと、時間切れの停止をする
void buzzerUpdate();
