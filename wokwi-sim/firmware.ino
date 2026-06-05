/*
 * IoT Smart Lighting System - Wokwi Simulation
 * Arduino UNO R3 + ESP-01 + Sensors + RGB LED + OLED
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ===== Pin Definitions =====
#define PIN_PIR_SENSOR      4
#define PIN_LIGHT_SENSOR_D  5
#define PIN_LIGHT_SENSOR_A  A0
#define PIN_LED_R           9
#define PIN_LED_G           10
#define PIN_LED_B           11
#define PIN_DHT11           7
#define PIN_BUTTON          8
#define PIN_OLED_SDA        A4
#define PIN_OLED_SCL        A5

// ===== System Config =====
#define SERIAL_BAUD         115200
#define DEBOUNCE_DELAY_MS   50
#define LONG_PRESS_MS       1000
#define PIR_COOLDOWN_MS     3000
#define LOOP_INTERVAL_MS    50
#define OLED_INTERVAL_MS    500
#define DHT_INTERVAL_MS     2000
#define OLED_ADDR           0x3C

// ===== Enums =====
enum class SystemMode : uint8_t { AUTO = 0, MANUAL = 1 };
enum class ButtonEvent : uint8_t { NONE = 0, SHORT_PRESS = 1, LONG_PRESS = 2 };

struct RgbColor { uint8_t r, g, b; };
namespace Colors {
    const RgbColor OFF    = {0, 0, 0};
    const RgbColor RED    = {255, 0, 0};
    const RgbColor GREEN  = {0, 255, 0};
    const RgbColor BLUE   = {0, 0, 255};
    const RgbColor WHITE  = {255, 255, 255};
    const RgbColor WARM   = {255, 200, 150};
}

// ===== OLED Display =====
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

char line_mode[16]  = "MODE:N/A";
char line_light[16] = "LIGHT:N/A";
char line_human[16] = "HUMAN:N/A";
char line_led[16]   = "LED:N/A";
char line_temp[16]  = "TEMP:--C";
char line_humi[16]  = "HUMI:--%";
bool oled_ready = false;
unsigned long last_oled_ms = 0;

// ===== Button =====
int btn_last_state = HIGH;
unsigned long btn_last_change_ms = 0;
unsigned long btn_press_start_ms = 0;
bool btn_long_fired = false;

// ===== PIR =====
bool pir_last_state = false;
unsigned long pir_last_trigger_ms = 0;

// ===== Light Sensor =====
bool light_dark = false;

// ===== LED =====
bool led_on = false;
RgbColor led_color = {0, 0, 0};

// ===== Mode =====
SystemMode current_mode = SystemMode::AUTO;
bool manual_led_on = false;
unsigned long last_update_ms = 0;

// ===== DHT11 (simulated) =====
float temperature = 26.5;
float humidity = 62.0;
unsigned long last_dht_ms = 0;

// ===== Functions =====

void led_setColor(uint8_t r, uint8_t g, uint8_t b) {
    led_color = {r, g, b};
    led_on = (r > 0 || g > 0 || b > 0);
    analogWrite(PIN_LED_R, r);
    analogWrite(PIN_LED_G, g);
    analogWrite(PIN_LED_B, b);
}

void led_turnOff() {
    led_color = {0, 0, 0};
    led_on = false;
    analogWrite(PIN_LED_R, 0);
    analogWrite(PIN_LED_G, 0);
    analogWrite(PIN_LED_B, 0);
}

void led_blink(uint8_t times, RgbColor color) {
    RgbColor saved = led_color;
    bool was_on = led_on;
    for (uint8_t i = 0; i < times; i++) {
        led_setColor(color.r, color.g, color.b);
        delay(80);
        led_turnOff();
        delay(80);
    }
    if (was_on) led_setColor(saved.r, saved.g, saved.b);
    else led_turnOff();
}

bool pir_isDetected() {
    bool current = digitalRead(PIN_PIR_SENSOR) == HIGH;
    unsigned long now = millis();
    if (current && !pir_last_state) pir_last_trigger_ms = now;
    if (current && (now - pir_last_trigger_ms < PIR_COOLDOWN_MS)) {
        pir_last_state = current;
        return true;
    }
    pir_last_state = current;
    return current;
}

bool light_isDark() {
    return digitalRead(PIN_LIGHT_SENSOR_D) == HIGH;
}

ButtonEvent button_scan() {
    int reading = digitalRead(PIN_BUTTON);
    unsigned long now = millis();
    if (reading != btn_last_state) btn_last_change_ms = now;
    if ((now - btn_last_change_ms) < DEBOUNCE_DELAY_MS) {
        btn_last_state = reading;
        return ButtonEvent::NONE;
    }
    btn_last_state = reading;
    if (reading == LOW) {
        if (btn_press_start_ms == 0) {
            btn_press_start_ms = now;
            btn_long_fired = false;
        }
        if (!btn_long_fired && (now - btn_press_start_ms) >= LONG_PRESS_MS) {
            btn_long_fired = true;
            return ButtonEvent::LONG_PRESS;
        }
    } else {
        btn_press_start_ms = 0;
    }
    return ButtonEvent::NONE;
}

void oled_showMode(const char* mode) { snprintf(line_mode, sizeof(line_mode), "MODE:%s", mode); }
void oled_showLight(const char* s) { snprintf(line_light, sizeof(line_light), "LIGHT:%s", s); }
void oled_showHuman(bool d) { snprintf(line_human, sizeof(line_human), "HUMAN:%s", d ? "YES" : "NO"); }
void oled_showLed(bool on, uint8_t r, uint8_t g, uint8_t b) {
    if (on) snprintf(line_led, sizeof(line_led), "LED:ON %d,%d,%d", r, g, b);
    else snprintf(line_led, sizeof(line_led), "LED:OFF");
}
void oled_showTemp(float t, float h) {
    snprintf(line_temp, sizeof(line_temp), "TEMP:%dC", (int)t);
    snprintf(line_humi, sizeof(line_humi), "HUMI:%d%%", (int)h);
}

void oled_refresh() {
    if (!oled_ready) return;
    unsigned long now = millis();
    if (now - last_oled_ms < OLED_INTERVAL_MS) return;
    last_oled_ms = now;
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);  display.println(line_mode);
    display.setCursor(0, 12); display.println(line_light);
    display.setCursor(0, 24); display.println(line_human);
    display.setCursor(0, 36); display.println(line_led);
    display.setCursor(0, 48); display.println(line_temp);
    display.setCursor(64, 48); display.println(line_humi);
    display.display();
}

void autoControl() {
    bool is_dark = light_isDark();
    bool human = pir_isDetected();
    if (is_dark && human) led_setColor(255, 200, 150);
    else led_turnOff();
}

// ===== Setup =====
void setup() {
    Serial.begin(SERIAL_BAUD);
    while (!Serial) { ; }
    Serial.println(F("=== IoT Smart Lighting System ==="));

    pinMode(PIN_PIR_SENSOR, INPUT);
    pinMode(PIN_LIGHT_SENSOR_D, INPUT);
    pinMode(PIN_LED_R, OUTPUT);
    pinMode(PIN_LED_G, OUTPUT);
    pinMode(PIN_LED_B, OUTPUT);
    pinMode(PIN_DHT11, INPUT_PULLUP);
    pinMode(PIN_BUTTON, INPUT_PULLUP);

    led_turnOff();

    if (display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
        oled_ready = true;
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(0, 0);
        display.println(F("IoT Lighting"));
        display.println(F("Starting..."));
        display.display();
    }

    Serial.println(F("System ready."));
}

// ===== Loop =====
void loop() {
    ButtonEvent btn = button_scan();
    if (btn == ButtonEvent::SHORT_PRESS) {
        if (current_mode == SystemMode::AUTO) current_mode = SystemMode::MANUAL;
        else current_mode = SystemMode::AUTO;
        Serial.print(F("[BTN] Mode -> "));
        Serial.println(current_mode == SystemMode::AUTO ? F("AUTO") : F("MANUAL"));
        led_blink(2, current_mode == SystemMode::AUTO ? Colors::GREEN : Colors::BLUE);
    } else if (btn == ButtonEvent::LONG_PRESS) {
        current_mode = SystemMode::AUTO;
        Serial.println(F("[BTN] Long press -> AUTO"));
        led_blink(5, Colors::GREEN);
    }

    unsigned long now = millis();
    if (now - last_update_ms >= LOOP_INTERVAL_MS) {
        last_update_ms = now;
        if (current_mode == SystemMode::AUTO) autoControl();
    }

    if (now - last_dht_ms >= DHT_INTERVAL_MS) {
        last_dht_ms = now;
        temperature += (random(-5, 6) / 10.0);
        temperature = constrain(temperature, 15.0, 40.0);
        humidity += (random(-10, 11) / 10.0);
        humidity = constrain(humidity, 30.0, 90.0);
    }

    oled_showMode(current_mode == SystemMode::AUTO ? "AUTO" : "MANUAL");
    oled_showLight(light_isDark() ? "DARK" : "BRIGHT");
    oled_showHuman(pir_isDetected());
    oled_showLed(led_on, led_color.r, led_color.g, led_color.b);
    oled_showTemp(temperature, humidity);
    oled_refresh();
}
