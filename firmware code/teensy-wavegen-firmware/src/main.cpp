// main.cpp: entry point. setup() initialises each module and starts the
// output (1 kHz sine). loop() turns input events into state changes, passes
// them to the DDS engine, and redraws the OLED only when something changed.
// The waveform itself is produced entirely by the DDS timer interrupt.
//
// AI-written: Claude (Anthropic), 2026-12-08 (skeleton), 2026-12-16.

#include <Arduino.h>
#include "config.h"
#include "dac.h"
#include "wavetables.h"
#include "dds.h"
#include "input.h"
#include "app.h"
#include "display.h"

void setup() {
    Serial.begin(115200);  // never waited on: must run without a PC

    dacInit();
    wavetablesInit();
    appInit();
    const AppState &s = appState();
    ddsInit(s.waveform, s.freqHz);  // output starts here

    inputInit();
    if (!displayInit() && Serial) {
        Serial.println("OLED not found at 0x3C");
    }
    displayDraw(s);
}

void loop() {
    if (!appHandle(inputPoll())) return;

    const AppState &s = appState();
    ddsSetWaveform(s.waveform);
    ddsSetFrequency(s.freqHz);
    displayDraw(s);
}
