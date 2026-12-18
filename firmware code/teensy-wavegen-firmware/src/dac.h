// dac.h: driver for the TLC7524 8-bit parallel DAC. This is the only module
// that touches the DAC pins (DB0-DB7, /WR, /CS from config.h).
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.
#pragma once
#include <Arduino.h>

// Configure the DAC pins as outputs and build the pin lookup tables.
// Holds /CS low (only device on the bus) and /WR high (latch closed).
// Call once from setup() before any dacWrite().
void dacInit();

// Latch one 8-bit code into the DAC. Safe to call from an ISR: no floats,
// no allocation, about 100 ns. Code 0 gives the most POSITIVE voltage at the
// BNC, because the analog output chain inverts.
void dacWrite(uint8_t code);
