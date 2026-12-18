// dds.h: direct digital synthesis engine. An IntervalTimer interrupt runs at
// DDS_SAMPLE_RATE_HZ; each tick adds a tuning word to a 32-bit phase
// accumulator and writes wavetable[phase >> (32 - WAVETABLE_BITS)] to the DAC.
//
//   tuning word = f_out * 2^32 / f_sample
//
// At 1 MHz the frequency resolution is 1e6 / 2^32 = 0.00023 Hz, so every
// whole-Hz setting is exact to well under 0.01 %.
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.
#pragma once
#include <Arduino.h>
#include "wavetables.h"

// Start the sample timer. Call after dacInit() and wavetablesInit().
void ddsInit(Waveform w, uint32_t freqHz);

// Change the output. Safe to call from loop() at any time: each is a single
// 32-bit store that the interrupt reads atomically.
void ddsSetWaveform(Waveform w);
void ddsSetFrequency(uint32_t freqHz);
