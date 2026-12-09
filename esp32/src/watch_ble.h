#pragma once

void bleBegin();

// 携帯探索の通知を、購読しているスマホに送る
void bleNotifyFindPhone();

// アプリから「時計を探す」の書き込みが来ていたら、その値（0x00 / 0x01）を取り出す。
// 来ていなければ -1。loop() で毎回呼ぶ。
int bleTakeFindWatchRequest();
