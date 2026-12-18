// wavetables.h: one cycle of each waveform as WAVETABLE_SIZE DAC codes. The
// DDS engine indexes these with the top WAVETABLE_BITS bits of its phase
// accumulator.
//
// The analog output chain inverts (code 0 = most positive voltage), so the
// tables are stored inverted: the BNC waveform starts at 0 V going positive,
// like the textbook shapes.
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.
#pragma once
#include <Arduino.h>

enum class Waveform : uint8_t { Sine, Square, Triangle, Count };

// 1024 points per cycle. The DAC has only 256 levels, so with 1024 points
// the sine and triangle change by at most 1 level per point: below about
// 1 kHz the output steps are as fine as an 8-bit DAC can make them.
// (With 256 points the sine jumped about 3 levels near zero.)
constexpr uint8_t WAVETABLE_BITS = 10;
constexpr uint16_t WAVETABLE_SIZE = 1u << WAVETABLE_BITS;

// Fill the tables. Call once from setup() before the DDS starts.
void wavetablesInit();

// Table for a waveform: WAVETABLE_SIZE codes.
const uint8_t *wavetableFor(Waveform w);

// Display name, e.g. "SINE".
const char *waveformName(Waveform w);
