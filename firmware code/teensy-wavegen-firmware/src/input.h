// input.h: rotary encoder and push buttons. Turns raw pin activity into
// events for the app. The encoder is read by pin interrupts so no clicks are
// lost while the OLED redraw blocks loop(); buttons are polled and debounced.
//
// AI-written: Claude (Anthropic), 2026-12-16.
#pragma once
#include <Arduino.h>

// Everything that happened since the previous inputPoll().
struct InputEvents {
    int32_t encoderDetents = 0;  // + = clockwise clicks, - = counter-clockwise
    bool encoderPressed = false;
    bool wavePressed = false;
    bool auxPressed = false;

    bool any() const {
        return encoderDetents != 0 || encoderPressed || wavePressed || auxPressed;
    }
};

// Set pin modes and attach the encoder interrupts. Call once from setup().
void inputInit();

// Collect events. Call every loop(); never blocks.
InputEvents inputPoll();
