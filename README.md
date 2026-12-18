# Microcontroller-Based Function Generator

A standalone function generator on a custom PCB. A Teensy 4.1 creates sine, square and triangle waves in software using direct digital synthesis, and an analog stage sets the amplitude and DC offset.

<p align="center">
  <img src="report/latex/figures/pcb_soldered.jpg" width="480" alt="Assembled board running a 1 kHz sine wave">
</p>

Design project for B EE 425, University of Washington Bothell, Autumn 2026. **[Read the full report (PDF)](report/Function_Generator_Report_FINAL.pdf)**

## At a glance

| | |
| --- | --- |
| **Waveforms** | Sine, square, triangle |
| **Frequency** | 10 Hz to 100 kHz in 1 Hz steps (seen on an oscilloscope from 20 Hz to 100 kHz) |
| **Amplitude** | Adjustable, 0 to ±5 V |
| **DC offset** | Adjustable, about ±3.3 V |
| **Sample rate** | 1 MHz, 8-bit |
| **Power** | 12 V DC adapter, no computer needed |
| **Size** | 100 × 100 mm PCB in a 3D-printed case |

## Output

| Sine | Square | Triangle |
| :---: | :---: | :---: |
| <img src="report/latex/figures/scope_sine.jpg" width="260" alt="Sine wave at 10 kHz"> | <img src="report/latex/figures/scope_square.jpg" width="260" alt="Square wave at 10 kHz"> | <img src="report/latex/figures/scope_triangle.jpg" width="260" alt="Triangle wave at 10 kHz"> |

All at 10 kHz and full amplitude. Above about 30 kHz the waves look stepped, because each cycle has fewer samples (only 10 at 100 kHz).

## How it works

<p align="center">
  <img src="report/latex/figures/block_diagram.png" width="600" alt="Block diagram of the signal path and power distribution">
</p>

1. A timer interrupt looks up one wavetable sample every microsecond.
2. The TLC7524 DAC and a TL072 op-amp turn it into a voltage.
3. Three more op-amp stages center the wave on 0 V, set the amplitude, then apply gain and DC offset.

## Controls

| Control | Action |
| --- | --- |
| Encoder: turn | Change frequency |
| Encoder: press | Change step size (1 Hz to 10 kHz) |
| Wave button | Sine → square → triangle |
| Preset button | Jump to 10 Hz, 100 Hz, 1 kHz, 10 kHz or 100 kHz |
| Two knobs | Amplitude and DC offset |

## Enclosure

<p align="center">
  <img src="report/latex/figures/enclosure_angled.png" width="480" alt="CAD model of the 3D-printed enclosure">
</p>

## Build the firmware

Install [PlatformIO](https://platformio.org/), connect the Teensy over USB, then run this in `firmware code/teensy-wavegen-firmware`:

```
pio run -t upload
```

The firmware was written with AI assistance (Claude, by Anthropic), as noted in the source files.

## Repository

| Folder | Contents |
| --- | --- |
| [`firmware code/`](firmware%20code/teensy-wavegen-firmware) | Teensy firmware (PlatformIO) |
| [`kicad/`](kicad) | Schematic, PCB layout and Gerbers |
| [`CAD/`](CAD) | Enclosure model and print files |
| [`report/`](report) | Final report, LaTeX source and images |
| [`datasheets/`](datasheets) | Component datasheets |
| [`ordering/`](ordering) | Parts orders |
