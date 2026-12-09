// config.h: pin map and project-wide constants. Matches the PCB netlist.
#pragma once
#include <Arduino.h>

// DAC (TLC7524CN). Array index = data bit number.
constexpr uint8_t PIN_DAC_DB[8] = {2, 3, 4, 5, 6, 7, 8, 9}; // DB0..DB7
constexpr uint8_t PIN_DAC_WR = 10;                          // /WR, active low
constexpr uint8_t PIN_DAC_CS = 11;                          // /CS, active low

// Rotary encoder (use INPUT_PULLUP)
constexpr uint8_t PIN_ENC_A = 14;
constexpr uint8_t PIN_ENC_B = 15;
constexpr uint8_t PIN_ENC_SW = 16; // pressed = LOW

// Buttons (use INPUT_PULLUP, pressed = LOW)
constexpr uint8_t PIN_BTN_WAVE = 17;
constexpr uint8_t PIN_BTN_AUX = 20;

// OLED on Wire (default I2C bus)
constexpr uint8_t PIN_OLED_SDA = 18;
constexpr uint8_t PIN_OLED_SCL = 19;
constexpr uint8_t OLED_ADDR = 0x3C;

// Debug
constexpr uint8_t PIN_DEBUG_LED = 13; // onboard LED, not routed on PCB
