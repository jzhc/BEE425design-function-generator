# BEE 425 Function Generator: Teensy 4.1 firmware

## Goal
Standalone DDS function generator on a custom PCB. Two-person class project (Jacky and Millard). Demo: Dec 18, 2026.

## How to work with me
- This is for skill building. For the DDS math, ISR and DAC driver, give hints and reasoning first, and review my code. Write full solutions only if I ask.
- I'm comfortable in C++, less so in C, new to RTOS. Skip beginner explanations. Tell me plainly when I'm wrong.
- Academic integrity: mark any AI-written code with a comment, and cite every library or borrowed snippet.
- Code quality is 25% of the grade: small modules, clear names, commented source.

## Requirements
- Waveforms: sine, square, triangle
- Frequency: 10 Hz to 100 kHz, adjustable, with selectable step size
- Display shows waveform, frequency and step size (no waveform plot needed)
- Runs without a computer, so never block waiting on Serial
- Amplitude (0 to 10 Vpp) and DC offset are analog pots. Firmware cannot read or set them.

## Build
PlatformIO, `board = teensy41`, Arduino framework. Adafruit SSD1306 and Adafruit GFX are already in `lib_deps`.

## Pin map
| Pin | Net | Notes |
|---|---|---|
| 2-9 | DAC DB0-DB7 | pin 2 = DB0. Not contiguous on one GPIO port |
| 10 | DAC /WR | active low |
| 11 | DAC /CS | active low |
| 13 | onboard LED | not routed; use for ISR timing |
| 14, 15 | encoder A, B | INPUT_PULLUP |
| 16 | encoder switch | INPUT_PULLUP, pressed = LOW |
| 17 | WAVE button | INPUT_PULLUP, pressed = LOW |
| 18, 19 | OLED SDA, SCL | `Wire`, address 0x3C, 128x64 |
| 20 | AUX button | INPUT_PULLUP, pressed = LOW, frequency presets 10 Hz, 100 Hz, 1 kHz, 10 kHz, 100 kHz |

## Architecture
- `include/config.h`: pins and constants
- `src/dac.*`: only code that touches the DAC pins
- `src/wavetables.*`: 1024-entry tables (WAVETABLE_BITS = 10)
- `src/dds.*`: 32-bit phase accumulator, IntervalTimer ISR at 1 MHz (budget checked in disassembly; scope check pending)
- `src/input.*`: encoder and debounced buttons, emits events
- `src/app.*`: state (waveform, frequency, step), clamping
- `src/display.*`: redraws only when state changes
- `src/main.cpp`: setup and loop

## Constraints
- ISR only adds, indexes and writes. No floats, Serial or I2C in it.
- DAC timing: check minimum write pulse, setup and hold in the TLC7524 datasheet (5 V supply).
- Encoder uses pin interrupts, because an OLED refresh blocks the loop for about 25 ms. DAC timer has higher priority.
- State shared with the ISR needs `volatile` and atomic updates.
- The analog chain inverts: DAC code 0 gives the most positive output. Account for this in the tables.

## Build order
1. DAC ramp  2. Fixed 1 kHz sine  3. All waveforms, 10 Hz and 100 kHz  4. Input and app over Serial  5. Display  6. Comments and citations

## Circuit
- Teensy 4.1
- TLC7524CN 8-bit parallel DAC, VDD 5 V, REF 3.3 V
- 2x TL072 dual op-amp: current-to-voltage, centering, amplitude buffer, gain/offset summer
- L7805 (+5 V), LT1054 (about -11 V), 12 V wall adapter, PJ-102A jack
- 2x 10k linear pots (amplitude, offset), BNC output
- EC11 encoder with switch, 2x B3F-1000 buttons, SSD1306 I2C OLED
