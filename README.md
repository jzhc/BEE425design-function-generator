# Microcontroller-Based Function Generator

A standalone function generator built on a custom PCB. A Teensy 4.1 uses direct digital synthesis (DDS) to drive an 8-bit DAC, and an analog output stage sets the amplitude and DC offset.

Design project for BEE 425, University of Washington Bothell, Fall 2026.

**Team:** Millard and Jacky

## Specifications

| **Parameter** | **Target** |
| --- | --- |
| Waveforms | Sine, square, triangle |
| Frequency range | 10 Hz to 100 kHz |
| Output amplitude | Adjustable, 0 V to ±5 V |
| DC offset | Adjustable |
| Display | Waveform mode, frequency, and step size |
| Power | External 12 V DC adapter |
| Operation | Standalone, no computer required |
| Enclosure | 3D-printed plastic chassis |

## Hardware

- **Microcontroller:** Teensy 4.1
- **DAC:** TLC7524CN, 8-bit parallel
- **Output stage:** TL072 op-amps with a BNC output
- **Display:** SSD1306 I2C OLED
- **Controls:** Rotary encoder (frequency and step size), pushbutton (waveform), potentiometers (amplitude and DC offset)
- **Power rails:** +12 V input, +5 V (L7805), -12 V (LT1054)
