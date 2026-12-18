// dac.cpp: TLC7524 parallel DAC driver.
//
// The 8 data pins (Teensy 2-9) are split across two GPIO ports with
// non-sequential bit positions (DB0-DB3 on GPIO9, DB4-DB7 on GPIO7), so one
// register write cannot set the byte. At init we build, for each port, a
// 256-entry table that maps a DAC code to that port's pin mask. A write is then
// one table lookup plus a CLEAR and SET register store per port. The SET/CLEAR
// registers are atomic, so other pins on the same port are not disturbed.
//
// Write cycle (datasheet SLAS061D, "operating sequence"): /CS stays low.
// Data is put on the bus while /WR is high, /WR goes low for tw(WR), and the
// rising edge of /WR latches the data. Data is set well before /WR falls, so
// tsu(D) is met; data next changes about 1 us later, so th(D) is met.
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.
// Uses the Teensy 4 core's digitalPinToBitMask/portSetRegister/
// portClearRegister/delayNanoseconds (PJRC Teensyduino core, cores/teensy4).

#include "dac.h"
#include "config.h"

namespace {

// One GPIO port that carries some of the data bits.
struct DacPort {
    volatile uint32_t *setReg;    // GPIOx_DR_SET
    volatile uint32_t *clearReg;  // GPIOx_DR_CLEAR
    uint32_t allMask;             // every data-bit pin on this port
    uint32_t maskForCode[256];    // pins to drive high for each code
};

constexpr uint8_t MAX_PORTS = 8;  // worst case: every bit on its own port
DacPort ports[MAX_PORTS];
uint8_t portCount = 0;

// Find the entry for a pin's port, adding a new one if needed.
DacPort &portFor(uint8_t pin) {
    volatile uint32_t *setReg = portSetRegister(pin);
    for (uint8_t i = 0; i < portCount; i++) {
        if (ports[i].setReg == setReg) return ports[i];
    }
    DacPort &p = ports[portCount++];
    p.setReg = setReg;
    p.clearReg = portClearRegister(pin);
    p.allMask = 0;
    for (uint32_t &m : p.maskForCode) m = 0;
    return p;
}

}  // namespace

void dacInit() {
    // Latch closed before anything else, so stray bus states are ignored.
    pinMode(PIN_DAC_WR, OUTPUT);
    digitalWriteFast(PIN_DAC_WR, HIGH);
    pinMode(PIN_DAC_CS, OUTPUT);
    digitalWriteFast(PIN_DAC_CS, LOW);  // single DAC: always selected

    portCount = 0;
    for (uint8_t bit = 0; bit < 8; bit++) {
        const uint8_t pin = PIN_DAC_DB[bit];
        pinMode(pin, OUTPUT);
        DacPort &p = portFor(pin);
        const uint32_t pinMask = digitalPinToBitMask(pin);
        p.allMask |= pinMask;
        for (uint16_t code = 0; code < 256; code++) {
            if (code & (1u << bit)) p.maskForCode[code] |= pinMask;
        }
    }

    dacWrite(DAC_MID_CODE);  // 0 V (code 0 would be the positive peak)
}

void dacWrite(uint8_t code) {
    // 1. Put the code on the bus (/WR high, so the latch ignores it).
    for (uint8_t i = 0; i < portCount; i++) {
        const DacPort &p = ports[i];
        const uint32_t high = p.maskForCode[code];
        *p.clearReg = p.allMask & ~high;
        *p.setReg = high;
    }
    // 2. Pulse /WR low; the rising edge latches the data.
    digitalWriteFast(PIN_DAC_WR, LOW);
    delayNanoseconds(DAC_WR_PULSE_NS);
    digitalWriteFast(PIN_DAC_WR, HIGH);
}
