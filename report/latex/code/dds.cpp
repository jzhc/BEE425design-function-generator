// dds.cpp: phase accumulator and sample-timer interrupt.
//
// The interrupt only adds, indexes and writes: no floats, no Serial, no I2C.
// It shares two values with loop(), the tuning word and the table pointer.
// Both are 32-bit, written by loop() with one store and read by the ISR with
// one load, which is atomic on the Cortex-M7, so no locking is needed.
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.
// Uses IntervalTimer from the PJRC Teensyduino core (cores/teensy4).

#include "dds.h"
#include "config.h"
#include "dac.h"

// IntervalTimer counts a 24 MHz clock and needs at least 18 ticks per period,
// so the sample rate must divide 24 MHz evenly (for an exact frequency) and
// be at most 1.333 MHz.
constexpr uint32_t PIT_CLOCK_HZ = 24000000;
static_assert(PIT_CLOCK_HZ % DDS_SAMPLE_RATE_HZ == 0,
              "DDS_SAMPLE_RATE_HZ must divide 24 MHz evenly");
static_assert(PIT_CLOCK_HZ / DDS_SAMPLE_RATE_HZ >= 18,
              "DDS_SAMPLE_RATE_HZ too high for IntervalTimer");

namespace {

// 32-bit phase -> table index (top WAVETABLE_BITS bits).
constexpr uint8_t PHASE_TO_INDEX_SHIFT = 32 - WAVETABLE_BITS;

IntervalTimer sampleTimer;

uint32_t phase = 0;                            // touched only by the ISR
volatile uint32_t tuningWord = 0;              // written by loop()
const uint8_t *volatile activeTable = nullptr; // written by loop()

// f * 2^32 / fs, rounded, in 64-bit so 100 kHz does not overflow.
uint32_t tuningWordFor(uint32_t freqHz) {
    const uint64_t scaled = static_cast<uint64_t>(freqHz) << 32;
    return static_cast<uint32_t>((scaled + DDS_SAMPLE_RATE_HZ / 2) / DDS_SAMPLE_RATE_HZ);
}

void sampleIsr() {
    if (DDS_TIMING_PIN) digitalWriteFast(PIN_DEBUG_LED, HIGH);
    phase += tuningWord;
    dacWrite(activeTable[phase >> PHASE_TO_INDEX_SHIFT]);
    if (DDS_TIMING_PIN) digitalWriteFast(PIN_DEBUG_LED, LOW);
}

}  // namespace

void ddsInit(Waveform w, uint32_t freqHz) {
    if (DDS_TIMING_PIN) pinMode(PIN_DEBUG_LED, OUTPUT);
    ddsSetWaveform(w);
    ddsSetFrequency(freqHz);
    sampleTimer.priority(DDS_ISR_PRIORITY);
    sampleTimer.begin(sampleIsr, 1000000.0f / DDS_SAMPLE_RATE_HZ);  // period, us
}

void ddsSetWaveform(Waveform w) { activeTable = wavetableFor(w); }

void ddsSetFrequency(uint32_t freqHz) { tuningWord = tuningWordFor(freqHz); }
