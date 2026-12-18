// display.cpp: the single generator screen. Text size 1 is 6x8 px per
// character (21 per line); size 2 is 12x16 px (10 per line).
//
//   SINE            ~    <- waveform name and icon
//   1000Hz               <- frequency, digit the knob changes is underlined
//     ^^
//   Step: 100 Hz
//   PUSH:step AUX:preset
//
// AI-assisted coding: Claude Opus (Anthropic), 2026.
// Library: Adafruit SSD1306 and Adafruit GFX (Adafruit Industries, BSD
// licence), https://github.com/adafruit/Adafruit_SSD1306

#include "display.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

namespace {

constexpr uint8_t SCREEN_W = 128;
constexpr uint8_t SCREEN_H = 64;
constexpr uint8_t CHAR_W2 = 12;  // text size 2 character width
constexpr uint8_t CHAR_H2 = 16;

// The frequency is shown as 6 right-aligned digits, so the digit for each
// step size (1, 10, 100 ... Hz) stays in the same column and can be
// underlined.
constexpr uint8_t FREQ_DIGITS = 6;
constexpr uint8_t FREQ_Y = 20;

Adafruit_SSD1306 oled(SCREEN_W, SCREEN_H, &Wire, -1);
bool present = false;

void printStepSize(uint32_t stepHz) {
    if (stepHz >= 1000) {
        oled.print(stepHz / 1000);
        oled.print(" kHz");
    } else {
        oled.print(stepHz);
        oled.print(" Hz");
    }
}

// Waveform icon in the top-right corner. "TRIANGLE" (8 chars x 12 px)
// ends at x = 96, so the icon fits in x = 100..127.
constexpr int16_t ICON_X = 100;
constexpr int16_t ICON_Y = 1;
constexpr int16_t ICON_W = 28;
constexpr int16_t ICON_H = 14;

// One cycle of the waveform as the BNC shows it, drawn with line segments.
void drawWaveIcon(Waveform w) {
    const int16_t left = ICON_X, right = ICON_X + ICON_W - 1;
    const int16_t top = ICON_Y, bottom = ICON_Y + ICON_H - 1;
    const int16_t mid = ICON_Y + ICON_H / 2;

    switch (w) {
        case Waveform::Sine: {
            int16_t prevY = mid;
            for (int16_t px = 1; px < ICON_W; px++) {
                const float phase = 2.0f * PI * px / (ICON_W - 1);
                const int16_t y = mid - lroundf((ICON_H / 2 - 1) * sinf(phase));
                oled.drawLine(left + px - 1, prevY, left + px, y, SSD1306_WHITE);
                prevY = y;
            }
            break;
        }
        case Waveform::Square: {
            const int16_t half = ICON_X + ICON_W / 2;
            oled.drawLine(left, bottom, left, top, SSD1306_WHITE);
            oled.drawLine(left, top, half, top, SSD1306_WHITE);
            oled.drawLine(half, top, half, bottom, SSD1306_WHITE);
            oled.drawLine(half, bottom, right, bottom, SSD1306_WHITE);
            oled.drawLine(right, bottom, right, top, SSD1306_WHITE);
            break;
        }
        case Waveform::Triangle: {
            const int16_t peakX = ICON_X + ICON_W / 4;
            const int16_t troughX = ICON_X + 3 * ICON_W / 4;
            oled.drawLine(left, mid, peakX, top, SSD1306_WHITE);
            oled.drawLine(peakX, top, troughX, bottom, SSD1306_WHITE);
            oled.drawLine(troughX, bottom, right, mid, SSD1306_WHITE);
            break;
        }
        default:
            break;
    }
}

// Column (0 = leftmost) of the frequency digit that the step size changes.
uint8_t stepDigitColumn(uint32_t stepHz) {
    uint8_t power = 0;
    while (stepHz >= 10) {
        stepHz /= 10;
        power++;
    }
    return FREQ_DIGITS - 1 - power;
}

}  // namespace

bool displayInit() {
    Wire.begin();
    Wire.beginTransmission(OLED_ADDR);
    if (Wire.endTransmission() != 0) return false;  // no ACK: no OLED

    present = oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
    if (!present) return false;
    oled.setTextColor(SSD1306_WHITE);
    oled.setTextWrap(false);
    return true;
}

void displayDraw(const AppState &s) {
    if (!present) return;
    oled.clearDisplay();

    oled.setTextSize(2);
    oled.setCursor(0, 0);
    oled.print(waveformName(s.waveform));
    drawWaveIcon(s.waveform);

    // Frequency, right-aligned in 6 digits, then "Hz".
    char digits[FREQ_DIGITS + 1];
    snprintf(digits, sizeof(digits), "%*lu", FREQ_DIGITS,
             static_cast<unsigned long>(s.freqHz));
    oled.setCursor(0, FREQ_Y);
    oled.print(digits);
    oled.print("Hz");

    // Underline the digit the encoder changes.
    const uint32_t stepHz = appStepHz();
    const int16_t ulX = stepDigitColumn(stepHz) * CHAR_W2;
    oled.fillRect(ulX, FREQ_Y + CHAR_H2, CHAR_W2 - 2, 2, SSD1306_WHITE);

    oled.setTextSize(1);
    oled.setCursor(0, 42);
    oled.print("Step: ");
    printStepSize(stepHz);

    oled.setCursor(0, 56);
    oled.print("PUSH:step AUX:preset");

    oled.display();
}
