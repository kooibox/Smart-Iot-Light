#include "hal/oled_display.h"

void OledDisplay::begin() {
    _ready = false;
}

void OledDisplay::clear() {
}

void OledDisplay::showMode(const char* mode) {
    (void)mode;
}

void OledDisplay::showLightStatus(const char* status) {
    (void)status;
}

void OledDisplay::showHumanDetected(bool detected) {
    (void)detected;
}

void OledDisplay::showLedStatus(bool on, uint8_t brightness) {
    (void)on;
    (void)brightness;
}

void OledDisplay::showTemperature(float temp, float humi) {
    (void)temp;
    (void)humi;
}

void OledDisplay::refresh() {
    unsigned long now = millis();
    if (now - _last_refresh_ms < OLED_INTERVAL_MS) {
        return;
    }
    _last_refresh_ms = now;
}
