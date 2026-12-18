// wavetables.cpp: builds the WAVETABLE_SIZE-entry tables at startup. Floating point is
// used here only (once, in setup), never in the DDS interrupt.
//
// Each table describes the wanted BNC voltage as a level 0..255
// (0 = most negative, 255 = most positive), then stores 255 - level because
// the analog chain inverts.
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.

#include "wavetables.h"
#include <math.h>

namespace {

constexpr uint16_t N = WAVETABLE_SIZE;
constexpr uint16_t HALF = N / 2;
constexpr uint8_t LEVEL_MAX = 255;

uint8_t sineTable[N];
uint8_t squareTable[N];
uint8_t triangleTable[N];

// Store a wanted output level, inverted for the analog chain.
uint8_t toDacCode(uint8_t level) { return LEVEL_MAX - level; }

// Sine centred on 127.5, full 0..255 swing, starting at the midpoint.
uint8_t sineLevel(uint16_t i) {
    const float phase = 2.0f * PI * i / N;
    return static_cast<uint8_t>(lroundf(127.5f + 127.5f * sinf(phase)));
}

// High for the first half cycle, low for the second (50 % duty).
uint8_t squareLevel(uint16_t i) { return i < HALF ? LEVEL_MAX : 0; }

// Starts at the midpoint like the sine: up to the peak at N/4, down to the
// trough at 3N/4, back to the midpoint. v is the shape from -1 to +1.
uint8_t triangleLevel(uint16_t i) {
    const float t = static_cast<float>(i) / N;  // 0..1 through the cycle
    float v;
    if (t < 0.25f) {
        v = 4.0f * t;           // rising, 0..1
    } else if (t < 0.75f) {
        v = 2.0f - 4.0f * t;    // falling, 1..-1
    } else {
        v = 4.0f * t - 4.0f;    // rising, -1..0
    }
    return static_cast<uint8_t>(lroundf(127.5f + 127.5f * v));
}

}  // namespace

void wavetablesInit() {
    for (uint16_t i = 0; i < N; i++) {
        sineTable[i] = toDacCode(sineLevel(i));
        squareTable[i] = toDacCode(squareLevel(i));
        triangleTable[i] = toDacCode(triangleLevel(i));
    }
}

const uint8_t *wavetableFor(Waveform w) {
    switch (w) {
        case Waveform::Square:   return squareTable;
        case Waveform::Triangle: return triangleTable;
        case Waveform::Sine:
        default:                 return sineTable;
    }
}

const char *waveformName(Waveform w) {
    switch (w) {
        case Waveform::Sine:     return "SINE";
        case Waveform::Square:   return "SQUARE";
        case Waveform::Triangle: return "TRIANGLE";
        default:                 return "?";
    }
}
