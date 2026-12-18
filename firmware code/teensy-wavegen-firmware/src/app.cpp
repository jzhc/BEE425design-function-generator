// app.cpp: state changes and clamping. No hardware access here.
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.

#include "app.h"

namespace {

constexpr uint32_t STEP_SIZES_HZ[] = {1, 10, 100, 1000, 10000};
constexpr uint8_t STEP_COUNT = sizeof(STEP_SIZES_HZ) / sizeof(STEP_SIZES_HZ[0]);

// AUX jumps to the next preset above the current frequency, wrapping to the
// first: one per decade, 10 Hz -> 100 Hz -> ... -> 100 kHz -> 10 Hz.
constexpr uint32_t PRESETS_HZ[] = {FREQ_MIN_HZ, 100, 1000, 10000, FREQ_MAX_HZ};

AppState state;

Waveform nextWaveform(Waveform w) {
    const uint8_t next = static_cast<uint8_t>(w) + 1;
    return next >= static_cast<uint8_t>(Waveform::Count) ? Waveform::Sine
                                                         : static_cast<Waveform>(next);
}

// freq + detents * step, clamped to the spec range. Signed 64-bit maths so
// a fast spin cannot wrap around.
uint32_t stepFrequency(uint32_t freqHz, int32_t detents, uint32_t stepHz) {
    int64_t f = static_cast<int64_t>(freqHz) + static_cast<int64_t>(detents) * stepHz;
    if (f < FREQ_MIN_HZ) f = FREQ_MIN_HZ;
    if (f > FREQ_MAX_HZ) f = FREQ_MAX_HZ;
    return static_cast<uint32_t>(f);
}

uint32_t nextPreset(uint32_t freqHz) {
    for (uint32_t preset : PRESETS_HZ) {
        if (preset > freqHz) return preset;
    }
    return PRESETS_HZ[0];
}

}  // namespace

void appInit() { state = AppState(); }

bool appHandle(const InputEvents &ev) {
    const AppState before = state;
    if (ev.wavePressed) state.waveform = nextWaveform(state.waveform);
    if (ev.encoderPressed) state.stepIndex = (state.stepIndex + 1) % STEP_COUNT;
    if (ev.encoderDetents != 0) {
        state.freqHz = stepFrequency(state.freqHz, ev.encoderDetents, appStepHz());
    }
    if (ev.auxPressed) state.freqHz = nextPreset(state.freqHz);
    return state.waveform != before.waveform || state.freqHz != before.freqHz ||
           state.stepIndex != before.stepIndex;
}

const AppState &appState() { return state; }

uint32_t appStepHz() { return STEP_SIZES_HZ[state.stepIndex]; }
