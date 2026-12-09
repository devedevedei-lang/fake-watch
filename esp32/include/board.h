// ボードと配線に関する定数。配線を変えたらここだけ直す。
#pragma once

#include <stdint.h>

// I2C（OLEDなど、I2Cの部品はすべてこの2本を共有する）
constexpr int I2C_SDA_PIN = 21;
constexpr int I2C_SCL_PIN = 22;

// OLED（SSD1306）
constexpr int OLED_WIDTH = 128;
constexpr int OLED_HEIGHT = 64;
constexpr uint8_t OLED_I2C_ADDR = 0x3C;

// ボタンモジュール（押すとLOW）
constexpr int BUTTON_PIN = 4;

// パッシブブザーモジュール（PWMの矩形波で鳴らす）
constexpr int BUZZER_PIN = 18;
