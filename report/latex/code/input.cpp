// input.cpp: encoder decoding and button debouncing.
//
// Encoder: both A and B interrupt on every edge. The ISR looks up the
// (previous state, new state) pair in a 16-entry table that gives +1, -1, or
// 0 for an invalid jump. Contact bounce on one line produces +1 then -1, which
// cancels, so no RC filter or timing is needed. This is the standard
// quadrature state-table method (as used in, e.g., PJRC's Encoder library);
// this implementation is written from scratch.
//
// Buttons: polled. A new level counts only after it has been stable for
// BUTTON_DEBOUNCE_MS; a press event fires on the stable HIGH -> LOW change.
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.

#include "input.h"
#include "config.h"

namespace {

// --- Encoder -----------------------------------------------------------------

// Index = (previous AB << 2) | new AB. Gray-code order 00 -> 01 -> 11 -> 10
// is one direction (+1); the reverse is -1; no change or a 2-step jump is 0.
constexpr int8_t QUAD_TABLE[16] = {
     0, +1, -1,  0,
    -1,  0,  0, +1,
    +1,  0,  0, -1,
     0, -1, +1,  0,
};

volatile int32_t encTransitions = 0;  // written only by the ISR
volatile uint8_t encPrevAB = 0;
int32_t encConsumed = 0;              // transitions already turned into detents

uint8_t readEncoderAB() {
    return (digitalReadFast(PIN_ENC_A) << 1) | digitalReadFast(PIN_ENC_B);
}

void encoderIsr() {
    const uint8_t ab = readEncoderAB();
    encTransitions += QUAD_TABLE[(encPrevAB << 2) | ab];
    encPrevAB = ab;
}

// Whole detents since the last call. A partial turn stays pending.
int32_t takeEncoderDetents() {
    // A 32-bit aligned load is atomic on the Cortex-M7 and the ISR is the
    // only writer, so no interrupt masking is needed here.
    const int32_t pending = encTransitions - encConsumed;
    const int32_t detents = pending / ENC_TRANSITIONS_PER_DETENT;
    encConsumed += detents * ENC_TRANSITIONS_PER_DETENT;
    return ENC_REVERSED ? -detents : detents;
}

// --- Buttons -----------------------------------------------------------------

class DebouncedButton {
public:
    explicit DebouncedButton(uint8_t pin) : pin_(pin) {}

    void init() { pinMode(pin_, INPUT_PULLUP); }

    // Returns true once per press (stable HIGH -> LOW).
    bool pressed(uint32_t nowMs) {
        const bool raw = digitalReadFast(pin_);
        if (raw != lastRaw_) {
            lastRaw_ = raw;
            changedAtMs_ = nowMs;
        }
        if (raw != stable_ && nowMs - changedAtMs_ >= BUTTON_DEBOUNCE_MS) {
            stable_ = raw;
            return stable_ == LOW;
        }
        return false;
    }

private:
    uint8_t pin_;
    bool stable_ = HIGH;  // released (pull-up)
    bool lastRaw_ = HIGH;
    uint32_t changedAtMs_ = 0;
};

DebouncedButton encoderSwitch(PIN_ENC_SW);
DebouncedButton waveButton(PIN_BTN_WAVE);
DebouncedButton auxButton(PIN_BTN_AUX);

}  // namespace

void inputInit() {
    pinMode(PIN_ENC_A, INPUT_PULLUP);
    pinMode(PIN_ENC_B, INPUT_PULLUP);
    encPrevAB = readEncoderAB();
    attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), encoderIsr, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PIN_ENC_B), encoderIsr, CHANGE);

    encoderSwitch.init();
    waveButton.init();
    auxButton.init();
}

InputEvents inputPoll() {
    const uint32_t now = millis();
    InputEvents ev;
    ev.encoderDetents = takeEncoderDetents();
    ev.encoderPressed = encoderSwitch.pressed(now);
    ev.wavePressed = waveButton.pressed(now);
    ev.auxPressed = auxButton.pressed(now);
    return ev;
}
