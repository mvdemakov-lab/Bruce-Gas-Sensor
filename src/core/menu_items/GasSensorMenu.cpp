#include "GasSensorMenu.h"

#include <Arduino.h>
#include <Wire.h>

#include "core/display.h"
#include "core/utils.h"
#include "modules/others/audio.h"
#include <globals.h>

namespace {

// ============================================================
// M5Stack C+2 / Unit MQ
// ============================================================

constexpr int GAS_I2C_SDA = 32;
constexpr int GAS_I2C_SCL = 33;
constexpr uint32_t GAS_I2C_SPEED = 400000;

// Gas thresholds
constexpr uint16_t BASELINE_ADC = 27;
constexpr uint16_t WARNING_ADC = 36;
constexpr uint16_t ALARM_ADC = 41;

// Alarm confirmation time
constexpr uint32_t ALARM_CONFIRM_MS = 5000;

// Sensor warm-up time.
// IMPORTANT:
// Unit MQ may internally report "ready" before the sensor
// has stabilized. We therefore keep the measurement screen
// disabled during this period.
constexpr uint32_t SENSOR_WARMUP_MS = 30000;

// ============================================================
// Display layout - 240 x 135
// ============================================================

constexpr int SCREEN_W = 240;
constexpr int SCREEN_H = 135;

// Header
constexpr int HEADER_X = 2;
constexpr int HEADER_Y = 2;
constexpr int HEADER_W = 236;
constexpr int HEADER_H = 25;

// Status box
constexpr int STATUS_X = 4;
constexpr int STATUS_Y = 30;
constexpr int STATUS_W = 232;
constexpr int STATUS_H = 34;

// Sensor values
constexpr int VALUES_Y = 67;
constexpr int VALUES_H = 35;

// Baseline / deviation
constexpr int INFO_Y = 103;
constexpr int INFO_H = 17;

// Bottom buttons
constexpr int FOOTER_X = 4;
constexpr int FOOTER_Y = 120;
constexpr int FOOTER_W = 232;
constexpr int FOOTER_H = 13;

// ============================================================
// Colors
// ============================================================

constexpr uint16_t COLOR_BG = 0x0000;
constexpr uint16_t COLOR_PANEL = 0x1082;
constexpr uint16_t COLOR_BORDER = 0x7BEF;
constexpr uint16_t COLOR_TEXT = 0xFFFF;

constexpr uint16_t COLOR_GREEN = 0x47E0;
constexpr uint16_t COLOR_YELLOW = 0xFFE0;
constexpr uint16_t COLOR_RED = 0xF800;

constexpr uint16_t COLOR_PURPLE = 0xA81F;
constexpr uint16_t COLOR_CYAN = 0x07FF;

// ============================================================
// Gas states
// ============================================================

enum class GasState : uint8_t { Normal, Warning, Alarm };

// ============================================================
// State helpers
// ============================================================

static const char *stateName(GasState state) {
    switch (state) {
        case GasState::Normal: return "NORMAL";

        case GasState::Warning: return "WARNING";

        case GasState::Alarm: return "GAS ALARM";
    }

    return "UNKNOWN";
}

static uint16_t stateColor(GasState state) {
    switch (state) {
        case GasState::Normal: return COLOR_GREEN;

        case GasState::Warning: return COLOR_YELLOW;

        case GasState::Alarm: return COLOR_RED;
    }

    return COLOR_TEXT;
}

// ============================================================
// State classification
// ============================================================

static GasState classify(uint16_t adc, uint32_t &alarmStart) {

    // Normal
    if (adc < WARNING_ADC) {
        alarmStart = 0;
        return GasState::Normal;
    }

    // Warning
    if (adc < ALARM_ADC) {
        alarmStart = 0;
        return GasState::Warning;
    }

    // ADC >= ALARM_ADC
    // The alarm must remain above the threshold
    // for several seconds before becoming an actual alarm.
    if (alarmStart == 0) { alarmStart = millis(); }

    if (millis() - alarmStart >= ALARM_CONFIRM_MS) { return GasState::Alarm; }

    return GasState::Warning;
}

// ============================================================
// Header
// ============================================================

static void drawHeader() {

    tft.fillRoundRect(HEADER_X, HEADER_Y, HEADER_W, HEADER_H, 7, COLOR_PANEL);

    tft.drawRoundRect(HEADER_X, HEADER_Y, HEADER_W, HEADER_H, 7, COLOR_BORDER);

    tft.setTextColor(COLOR_TEXT, COLOR_PANEL);
    tft.setTextSize(2);
    tft.setCursor(10, 7);
    tft.print("GAS SENSOR");
}

// ============================================================
// Status icon
// ============================================================

static void drawStatusIcon(GasState state) {

    const int cx = 20;
    const int cy = STATUS_Y + STATUS_H / 2;

    const uint16_t color = stateColor(state);

    tft.fillCircle(cx, cy, 12, color);

    if (state == GasState::Normal) {

        // Check mark
        tft.drawLine(cx - 6, cy, cx - 1, cy + 5, TFT_WHITE);

        tft.drawLine(cx - 1, cy + 5, cx + 7, cy - 6, TFT_WHITE);

    } else if (state == GasState::Warning) {

        // Exclamation mark
        tft.fillRect(cx - 1, cy - 7, 3, 10, TFT_BLACK);

        tft.fillRect(cx - 1, cy + 5, 3, 3, TFT_BLACK);

    } else {

        // Cross
        tft.drawLine(cx - 6, cy - 6, cx + 6, cy + 6, TFT_WHITE);

        tft.drawLine(cx + 6, cy - 6, cx - 6, cy + 6, TFT_WHITE);
    }
}

// ============================================================
// Status
// ============================================================

static void drawStatus(GasState state) {

    const uint16_t color = stateColor(state);

    tft.fillRoundRect(STATUS_X, STATUS_Y, STATUS_W, STATUS_H, 8, COLOR_BG);

    tft.drawRoundRect(STATUS_X, STATUS_Y, STATUS_W, STATUS_H, 8, color);

    drawStatusIcon(state);

    tft.setTextColor(color, COLOR_BG);
    tft.setTextSize(3);

    if (state == GasState::Normal) {

        tft.setCursor(55, 37);
        tft.print("NORMAL");

    } else if (state == GasState::Warning) {

        tft.setCursor(48, 37);
        tft.print("WARNING");

    } else {

        tft.setCursor(47, 37);
        tft.print("GAS ALARM");
    }
}

// ============================================================
// Metric helper
// ============================================================

static void
drawMetric(int centerX, const char *label, const char *value, const char *unit, uint16_t valueColor) {

    // Label
    tft.setTextSize(1);
    tft.setTextColor(COLOR_TEXT, COLOR_BG);

    int labelWidth = strlen(label) * 6;

    tft.setCursor(centerX - labelWidth / 2, VALUES_Y);

    tft.print(label);

    // Value
    tft.setTextSize(2);
    tft.setTextColor(valueColor, COLOR_BG);

    int valueWidth = strlen(value) * 12;

    tft.setCursor(centerX - valueWidth / 2, VALUES_Y + 11);

    tft.print(value);

    // Unit
    if (unit != nullptr && unit[0] != '\0') {

        tft.setTextSize(1);
        tft.setTextColor(COLOR_TEXT, COLOR_BG);

        int unitWidth = strlen(unit) * 6;

        tft.setCursor(centerX - unitWidth / 2, VALUES_Y + 28);

        tft.print(unit);
    }
}

// ============================================================
// Sensor metrics
// ============================================================

static void drawMetrics(uint16_t adc, uint16_t voltage, float temperature, GasState state) {

    // Clear metrics area only.
    tft.fillRect(0, VALUES_Y - 1, SCREEN_W, VALUES_H + 1, COLOR_BG);

    // Vertical separators
    tft.drawFastVLine(80, VALUES_Y + 3, 30, COLOR_BORDER);

    tft.drawFastVLine(159, VALUES_Y + 3, 30, COLOR_BORDER);

    char adcText[12];
    char mvText[12];
    char tempText[16];

    snprintf(adcText, sizeof(adcText), "%u", adc);

    snprintf(mvText, sizeof(mvText), "%u", voltage);

    snprintf(tempText, sizeof(tempText), "%.1f", temperature);

    uint16_t valueColor = stateColor(state);

    drawMetric(40, "ADC", adcText, "", valueColor);

    drawMetric(120, "mV", mvText, "mV", valueColor);

    drawMetric(200, "TEMP", tempText, "C", valueColor);
}

// ============================================================
// Baseline / deviation
// ============================================================

static void drawInfo(uint16_t adc, GasState state) {

    float deviation = 0.0f;

    if (BASELINE_ADC != 0) { deviation = ((float)adc - (float)BASELINE_ADC) / (float)BASELINE_ADC * 100.0f; }

    // Clear info area only.
    tft.fillRect(0, INFO_Y - 2, SCREEN_W, INFO_H + 2, COLOR_BG);

    // Horizontal separator
    tft.drawFastHLine(8, INFO_Y - 2, 224, COLOR_BORDER);

    // Vertical separator
    tft.drawFastVLine(120, INFO_Y + 1, 14, COLOR_BORDER);

    // Baseline label
    tft.setTextSize(1);
    tft.setTextColor(COLOR_TEXT, COLOR_BG);

    tft.setCursor(39, INFO_Y);

    tft.print("BASELINE");

    char baselineText[12];

    snprintf(baselineText, sizeof(baselineText), "%u", BASELINE_ADC);

    tft.setCursor(58, INFO_Y + 9);

    tft.print(baselineText);

    // Deviation label
    tft.setCursor(157, INFO_Y);

    tft.print("DEVIATION");

    char deviationText[16];

    snprintf(deviationText, sizeof(deviationText), "%+.1f%%", deviation);

    tft.setTextColor(stateColor(state), COLOR_BG);

    tft.setCursor(173, INFO_Y + 9);

    tft.print(deviationText);
}

// ============================================================
// Button
// ============================================================

static void drawButton(int x, int y, const char *key, const char *text) {

    // Purple key
    tft.fillRoundRect(x, y, 20, 12, 2, COLOR_PURPLE);

    tft.setTextColor(TFT_WHITE, COLOR_PURPLE);

    tft.setTextSize(1);

    tft.setCursor(x + 6, y + 2);

    tft.print(key);

    // Button text
    tft.setTextColor(COLOR_TEXT, COLOR_BG);

    tft.setCursor(x + 29, y + 2);

    tft.print(text);
}

// ============================================================
// Footer
// ============================================================

static void drawFooter(GasState state, bool soundMuted) {

    // Clear footer
    tft.fillRect(0, FOOTER_Y - 2, SCREEN_W, FOOTER_H + 2, COLOR_BG);

    // Separator
    tft.drawFastHLine(0, FOOTER_Y - 2, SCREEN_W, COLOR_BORDER);

    // Footer border
    tft.drawRoundRect(FOOTER_X, FOOTER_Y, FOOTER_W, FOOTER_H, 5, COLOR_CYAN);

    // A button
    if (state == GasState::Alarm) {

        drawButton(16, FOOTER_Y, "A", soundMuted ? "SOUND OFF" : "MUTE");

    } else {

        drawButton(16, FOOTER_Y, "A", "MUTE");
    }

    // Center separator
    tft.drawFastVLine(120, FOOTER_Y + 2, 9, COLOR_BORDER);

    // B button
    drawButton(132, FOOTER_Y, "B", "BACK");
}

// ============================================================
// Error screen
// ============================================================

static void drawErrorScreen() {

    tft.fillScreen(COLOR_BG);

    drawHeader();

    // Error status box
    tft.drawRoundRect(4, 32, 232, 43, 8, COLOR_RED);

    // Icon
    tft.fillCircle(22, 53, 11, COLOR_RED);

    tft.setTextColor(TFT_WHITE, COLOR_RED);

    tft.setTextSize(2);

    tft.setCursor(19, 45);

    tft.print("!");

    // Error text
    tft.setTextColor(COLOR_RED, COLOR_BG);

    tft.setTextSize(2);

    tft.setCursor(43, 43);

    tft.print("SENSOR ERROR");

    tft.setTextSize(1);

    tft.setTextColor(COLOR_TEXT, COLOR_BG);

    tft.setCursor(43, 60);

    tft.print("Check Unit MQ connection");

    drawFooter(GasState::Normal, false);
}

// ============================================================
// Warm-up screen
// ============================================================

static bool showWarmupScreen() {

    tft.fillScreen(COLOR_BG);

    drawHeader();

    // Main title
    tft.setTextColor(COLOR_GREEN, COLOR_BG);

    tft.setTextSize(2);

    tft.setCursor(8, 45);

    tft.print("SENSOR READY");

    // Description
    tft.setTextColor(COLOR_TEXT, COLOR_BG);

    tft.setTextSize(1);

    tft.setCursor(8, 66);

    tft.print("Heating sensor...");

    tft.setCursor(8, 78);

    tft.print("Please wait");

    drawFooter(GasState::Normal, false);

    // Warm-up timer
    uint32_t warmupStart = millis();

    while (millis() - warmupStart < SENSOR_WARMUP_MS) {

        if (check(SelPress) || check(EscPress)) { return false; }

        // Show remaining seconds without
        // redrawing the entire screen.
        static int lastSeconds = -1;

        int remainingSeconds = (SENSOR_WARMUP_MS - (millis() - warmupStart) + 999) / 1000;

        if (remainingSeconds != lastSeconds) {

            lastSeconds = remainingSeconds;

            tft.fillRect(8, 90, 220, 18, COLOR_BG);

            tft.setTextColor(COLOR_TEXT, COLOR_BG);

            tft.setTextSize(1);

            tft.setCursor(8, 92);

            tft.printf("Stabilizing sensor: %d s", remainingSeconds);
        }

        delay(50);
    }

    return true;
}

// ============================================================
// Main measurement screen - first draw
// ============================================================

static void drawInitialMeasurementScreen(
    GasState state, uint16_t adc, uint16_t voltage, float temperature, bool soundMuted
) {

    tft.fillScreen(COLOR_BG);

    drawHeader();

    drawStatus(state);

    drawMetrics(adc, voltage, temperature, state);

    drawInfo(adc, state);

    drawFooter(state, soundMuted);
}

// ============================================================
// Update only dynamic parts
// ============================================================

static void updateMeasurementScreen(
    GasState state, uint16_t adc, uint16_t voltage, float temperature, bool soundMuted, GasState previousState
) {

    // --------------------------------------------------------
    // State changed
    // --------------------------------------------------------

    if (state != previousState) {

        // Only status area
        tft.fillRoundRect(STATUS_X, STATUS_Y, STATUS_W, STATUS_H, 8, COLOR_BG);

        drawStatus(state);

        // Footer changes if alarm state changes
        drawFooter(state, soundMuted);
    }

    // --------------------------------------------------------
    // Values
    // --------------------------------------------------------

    drawMetrics(adc, voltage, temperature, state);

    // --------------------------------------------------------
    // Baseline / deviation
    // --------------------------------------------------------

    drawInfo(adc, state);

    // --------------------------------------------------------
    // Footer
    // --------------------------------------------------------

    if (state == GasState::Alarm) { drawFooter(state, soundMuted); }
}

} // namespace

// ============================================================
// Menu
// ============================================================

void GasSensorMenu::optionsMenu() { runSensor(); }

// ============================================================
// Icon
// ============================================================

void GasSensorMenu::drawIcon(float scale) {

    clearIconArea();

    int r = max(12, (int)(22 * scale));

    tft.drawCircle(iconCenterX, iconCenterY, r, bruceConfig.priColor);

    tft.drawCircle(iconCenterX, iconCenterY, r - 5, bruceConfig.priColor);

    tft.setTextSize(max(1, (int)(2 * scale)));

    tft.setTextColor(bruceConfig.priColor, bruceConfig.bgColor);

    tft.drawCentreString("GAS", iconCenterX, iconCenterY - 8, 1);
}

// ============================================================
// Main sensor screen
// ============================================================

void GasSensorMenu::runSensor() {

    M5UnitMQ unitMQ;

    uint32_t alarmStart = 0;
    uint32_t lastBeep = 0;
    uint32_t lastSensorUpdate = 0;

    GasState state = GasState::Normal;
    GasState previousState = GasState::Normal;

    bool soundMuted = false;

    // ========================================================
    // I2C
    // ========================================================

    Wire.begin(GAS_I2C_SDA, GAS_I2C_SCL, GAS_I2C_SPEED);

    // ========================================================
    // Initialization screen
    // ========================================================

    tft.fillScreen(COLOR_BG);

    drawHeader();

    tft.setTextColor(COLOR_TEXT, COLOR_BG);

    tft.setTextSize(2);

    tft.setCursor(8, 45);

    tft.print("Initializing...");

    tft.setTextSize(1);

    tft.setCursor(8, 66);

    tft.print("Connecting to Unit MQ");

    drawFooter(GasState::Normal, false);

    // ========================================================
    // Connect to Unit MQ
    // ========================================================

    while (!unitMQ.begin(&Wire, UNIT_MQ_I2C_BASE_ADDR, GAS_I2C_SDA, GAS_I2C_SCL, GAS_I2C_SPEED)) {

        if (check(SelPress) || check(EscPress)) { return; }

        delay(250);
    }

    // ========================================================
    // Configure MQ
    // ========================================================

    unitMQ.setHeatMode(HEAT_MODE_CONTINUOUS);

    unitMQ.setLEDState(LED_WORK_STATUS_ON);

    // ========================================================
    // Sensor warm-up
    // ========================================================

    if (!showWarmupScreen()) { return; }

    // ========================================================
    // First sensor reading
    // ========================================================

    const uint16_t initialAdc = unitMQ.getMQADC12bit();

    const uint16_t initialVoltage = unitMQ.getMQVoltage();

    const uint16_t initialNtcResistance = unitMQ.getNTCResistance();

    const float initialTemperature = unitMQ.getNTCTemperature(initialNtcResistance);

    state = classify(initialAdc, alarmStart);

    previousState = state;

    // ========================================================
    // First screen
    // ========================================================

    drawInitialMeasurementScreen(state, initialAdc, initialVoltage, initialTemperature, soundMuted);

    lastSensorUpdate = millis();

    // ========================================================
    // Main loop
    // ========================================================

    while (true) {

        // ----------------------------------------------------
        // A / UP = mute alarm
        // ----------------------------------------------------

        if (check(PrevPress)) {

            if (state == GasState::Alarm) {

                soundMuted = !soundMuted;

                if (soundMuted) { _tone(0, 0); }

                drawFooter(state, soundMuted);
            }
        }

        // ----------------------------------------------------
        // B / SELECT / ESC = back
        // ----------------------------------------------------

        if (check(SelPress) || check(EscPress)) {

            _tone(0, 0);

            returnToMenu = false;

            return;
        }

        // ----------------------------------------------------
        // Read sensor approximately 5 times per second
        // ----------------------------------------------------

        if (millis() - lastSensorUpdate >= 200) {

            lastSensorUpdate = millis();

            // ------------------------------------------------
            // Validate sensor
            // ------------------------------------------------

            const mq_adc_valid_tags_t validTags = unitMQ.getValidTags();

            if (validTags != VALID_TAG_VALID) {

                drawErrorScreen();

                delay(200);

                continue;
            }

            // ------------------------------------------------
            // Read values
            // ------------------------------------------------

            const uint16_t adc = unitMQ.getMQADC12bit();

            const uint16_t voltage = unitMQ.getMQVoltage();

            const uint16_t ntcResistance = unitMQ.getNTCResistance();

            const float temperature = unitMQ.getNTCTemperature(ntcResistance);

            // ------------------------------------------------
            // Determine state
            // ------------------------------------------------

            previousState = state;

            state = classify(adc, alarmStart);

            // ------------------------------------------------
            // Re-arm alarm sound after returning to normal
            // ------------------------------------------------

            if (state == GasState::Normal && previousState != GasState::Normal) { soundMuted = false; }

            // ------------------------------------------------
            // Update display
            //
            // IMPORTANT:
            // No fillScreen() here.
            // This prevents the visible flashing.
            // ------------------------------------------------

            updateMeasurementScreen(state, adc, voltage, temperature, soundMuted, previousState);
        }

        // ----------------------------------------------------
        // Alarm sound
        // ----------------------------------------------------

        if (state == GasState::Normal) {

            // No sound

        } else if (state == GasState::Warning) {

            if (millis() - lastBeep >= 2000) {

                _tone(1200, 150);

                lastBeep = millis();
            }

        } else if (state == GasState::Alarm) {

            if (!soundMuted && millis() - lastBeep >= 400) {

                _tone(2500, 300);

                lastBeep = millis();
            }

            if (soundMuted) { _tone(0, 0); }
        }

        delay(10);
    }
}
