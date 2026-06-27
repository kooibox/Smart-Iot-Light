#include "oled_display.h"
#include <Wire.h>
#include "SSD1306Ascii.h"
#include "SSD1306AsciiWire.h"
#include "pin_config.h"

static SSD1306AsciiWire oled;

void OledDisplay::begin() {
    Wire.begin(PIN_OLED_SDA, PIN_OLED_SCL);
    Wire.setClock(400000L);

    DBG_PRINT(F("[OLED] Init 0x"));
    DBG_PRINTLN(String(OLED_ADDR, HEX));
    oled.begin(&Adafruit128x64, OLED_ADDR);
    _ready = true;
    oled.setFont(System5x7);
    oled.clear();
    oled.setCursor(0, 0);
    oled.print(F("OLED OK"));
    DBG_PRINTLN(F("[OLED] OK"));
}

void OledDisplay::clear() {
    if (!_ready) return;
    oled.clear();
}

void OledDisplay::showMode(const char* mode) {
    snprintf(_line_mode, sizeof(_line_mode), "M:%s", mode);
}

void OledDisplay::showLightStatus(const char* status) {
    snprintf(_line_light, sizeof(_line_light), "L:%s", status);
}

void OledDisplay::showHumanDetected(bool detected) {
    snprintf(_line_human, sizeof(_line_human), "P:%s", detected ? "YES" : "NO ");
}

void OledDisplay::showLedStatus(bool on, uint8_t r, uint8_t g, uint8_t b) {
    if (on && (r || g || b)) {
        snprintf(_line_led, sizeof(_line_led), "LED:%d %d %d", r, g, b);
    } else {
        snprintf(_line_led, sizeof(_line_led), "LED:OFF");
    }
}

void OledDisplay::showTemperature(float temp, float humi) {
    snprintf(_line_temp, sizeof(_line_temp), "T:%d.%dC", (int)temp, (int)(temp*10)%10);
    snprintf(_line_humi, sizeof(_line_humi), "H:%d.%d%%", (int)humi, (int)(humi*10)%10);
}

void OledDisplay::showIp(const char* ip) {
    snprintf(_line_ip, sizeof(_line_ip), "IP:%s", ip);
}

void OledDisplay::showCommand(const char* cmd) {
    snprintf(_line_cmd, sizeof(_line_cmd), ">>%s", cmd);
    _cmd_expire_ms = millis() + 3000;
}

void OledDisplay::refresh() {
    if (!_ready) return;
    unsigned long now = millis();
    if (now - _last_refresh_ms < OLED_INTERVAL_MS) return;
    _last_refresh_ms = now;

    oled.clear();
    oled.setFont(System5x7);

    // SSD1306Ascii: setCursor(col_chars, row) row=0~7 (8px per row)
    // col_chars = character column index (font 5x7 = ~6px wide)
    oled.setCursor(0, 0);
    oled.print(_line_mode);
    oled.setCursor(64, 0);
    oled.print(_line_light);

    oled.setCursor(0, 1);
    oled.print(_line_human);
    oled.setCursor(64, 1);
    oled.print(_line_temp);

    oled.setCursor(0, 2);
    oled.print(_line_humi);

    oled.setCursor(0, 3);
    oled.print(_line_ip);

    oled.setCursor(0, 4);
    oled.print(_line_led);

    if (now < _cmd_expire_ms && _line_cmd[0]) {
        oled.setCursor(0, 5);
        oled.print(_line_cmd);
    }
}
