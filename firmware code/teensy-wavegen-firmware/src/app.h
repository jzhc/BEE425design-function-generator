// app.h: user-facing state of the generator (waveform, frequency, step size)
// and the rules for changing it from input events.
//
// Controls:
//   WAVE button    next waveform (sine -> square -> triangle)
//   Turn encoder   frequency +/- step size, clamped to 10 Hz .. 100 kHz
//   Push encoder   next step size (1, 10, 100, 1k, 10k Hz)
//   AUX button     next decade preset: 10, 100, 1k, 10k, 100k Hz, then wraps
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.
#pragma once
#include <Arduino.h>
#include "input.h"
#include "wavetables.h"

constexpr uint32_t FREQ_MIN_HZ = 10;
constexpr uint32_t FREQ_MAX_HZ = 100000;

struct AppState {
    Waveform waveform = Waveform::Sine;
    uint32_t freqHz = 1000;
    uint8_t stepIndex = 2;  // index into the step-size list (100 Hz)
};

void appInit();

// Apply input events. Returns true if the state changed.
bool appHandle(const InputEvents &ev);

const AppState &appState();
uint32_t appStepHz();  // current step size in Hz
