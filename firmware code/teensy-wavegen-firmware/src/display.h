// display.h: SSD1306 128x64 OLED on Wire (I2C, 0x3C). Shows waveform,
// frequency and step size. A full redraw blocks loop() for about 25 ms (the
// DDS interrupt keeps running), so main calls displayDraw() only when the
// state changed.
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.
// Library: Adafruit SSD1306 and Adafruit GFX (Adafruit Industries, BSD
// licence), https://github.com/adafruit/Adafruit_SSD1306
#pragma once
#include <Arduino.h>
#include "app.h"

// Start the OLED. Returns false if nothing answers at OLED_ADDR; the
// generator then keeps running without a display.
bool displayInit();

// Redraw the whole screen for the given state.
void displayDraw(const AppState &state);
