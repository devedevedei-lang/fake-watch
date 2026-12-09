// ボタンモジュール：押された瞬間を検出する
#pragma once

void buttonBegin();

// 押された瞬間に1回だけ true を返す（チャタリング対策込み）。loop() で毎回呼ぶ。
bool buttonWasPressed();
