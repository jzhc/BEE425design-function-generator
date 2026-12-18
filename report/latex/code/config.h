// config.h: pin map and project-wide constants. Matches the PCB netlist.
#pragma once
#include <Arduino.h>

// DAC (TLC7524CN). Array index = data bit number.
constexpr uint8_t PIN_DAC_DB[8] = {2, 3, 4, 5, 6, 7, 8, 9}; // DB0..DB7
constexpr uint8_t PIN_DAC_WR = 10;                          // /WR, active low
constexpr uint8_t PIN_DAC_CS = 11;                          // /CS, active low

// TLC7524 write timing at VDD = 5 V (datasheet SLAS061D, recommended
// operating conditions): tw(WR) >= 40 ns, tsu(D) >= 25 ns, th(D) >= 10 ns,
// tsu(CS) >= 40 ns, th(CS) >= 0. We use the /WR pulse width with margin.
constexpr uint32_t DAC_WR_PULSE_NS = 50;

// Analog chain (from the KiCad schematic). Firmware only sets the DAC code;
// amplitude (RV1) and DC offset (RV2) are set by the pots in hardware.
//   V_DAC (U1 pin 1) = -3.3 V * code / 256         (I-to-V, RFB)
//   V_CTR (U1 pin 7) = -(V_DAC + 3.3 V * 10k/20k)  (centering: -1.65..+1.64 V)
//   BNC              = -3 * k * V_CTR - V_OFS      (k = RV1 0..1, about +/-5 V)
// Net effect: code 0 gives the most POSITIVE output (the chain inverts).
constexpr uint8_t DAC_MID_CODE = 128;  // 0 V before the offset

// DDS sample clock. One DAC write per tick from an IntervalTimer interrupt.
// 1 MHz gives 10 samples per cycle at 100 kHz and 100,000 at 10 Hz.
constexpr uint32_t DDS_SAMPLE_RATE_HZ = 1000000;
// Highest priority, so the OLED and encoder can never delay a sample.
constexpr uint8_t DDS_ISR_PRIORITY = 0;
// true: pin 13 is high while the DDS interrupt runs (for a scope/logic probe).
constexpr bool DDS_TIMING_PIN = false;

// Rotary encoder (use INPUT_PULLUP)
constexpr uint8_t PIN_ENC_A = 14;
constexpr uint8_t PIN_ENC_B = 15;
constexpr uint8_t PIN_ENC_SW = 16; // pressed = LOW

// EC11 quadrature: valid transitions per detent click. Most EC11s are 4.
// If one click moves the value by 2 or by half, change this to 2 or 4.
constexpr int32_t ENC_TRANSITIONS_PER_DETENT = 4;
// Set true if turning clockwise lowers the value.
constexpr bool ENC_REVERSED = false;

// Buttons and encoder switch: a level must hold this long to count.
constexpr uint32_t BUTTON_DEBOUNCE_MS = 20;

// Buttons (use INPUT_PULLUP, pressed = LOW)
constexpr uint8_t PIN_BTN_WAVE = 17;
constexpr uint8_t PIN_BTN_AUX = 20;

// OLED on Wire (default I2C bus)
constexpr uint8_t PIN_OLED_SDA = 18;
constexpr uint8_t PIN_OLED_SCL = 19;
constexpr uint8_t OLED_ADDR = 0x3C;

// Debug
constexpr uint8_t PIN_DEBUG_LED = 13; // onboard LED, not routed on PCB
