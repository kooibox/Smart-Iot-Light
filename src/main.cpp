#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"
#include "hal/pir_sensor.h"
#include "hal/light_sensor.h"
#include "hal/led_controller.h"
#include "hal/button.h"
#include "hal/dht11_sensor.h"
#include "hal/oled_display.h"
#include "network/wifi_manager.h"
#include "network/web_server.h"
#include "application/mode_manager.h"

// ---------------------------------------------------------------------------
// Global objects
// ---------------------------------------------------------------------------
PirSensor       g_pir;
LightSensor     g_light;
LedController   g_led;
Button          g_button;
Dht11Sensor     g_dht;
OledDisplay     g_oled;
WifiManager     g_wifi;
ModeManager     g_modeMgr(g_pir, g_light, g_led);
WebServer       g_web(g_wifi, g_modeMgr);

// WiFi credentials (configure for your network)
const char* WIFI_SSID     = "YOUR_SSID";
const char* WIFI_PASSWORD = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
    Serial.begin(SERIAL_BAUD);
    while (!Serial) { ; }

    Serial.println(F("=== IoT Smart Lighting System ==="));

    g_pir.begin();
    g_light.begin();
    g_led.begin();
    g_button.begin();
    g_dht.begin();
    g_modeMgr.begin();
    g_oled.begin();

    Serial.println(F("Connecting to WiFi..."));
    if (g_wifi.connect(WIFI_SSID, WIFI_PASSWORD)) {
        Serial.print(F("WiFi connected. IP: "));
        Serial.println(g_wifi.localIP());
    } else {
        Serial.println(F("WiFi connection failed"));
    }

    g_web.begin();

    Serial.println(F("System ready."));
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
    // Button mode toggle
    if (g_button.isPressed()) {
        g_modeMgr.toggleMode();
    }

    // Auto mode control logic
    g_modeMgr.update();

    // Web client handling
    g_web.handleClient();

    // --- Display update ---
    SystemMode mode = g_modeMgr.currentMode();
    g_oled.showMode(mode == SystemMode::AUTO ? "AUTO" : "MANUAL");
    g_oled.showLightStatus(g_light.isDark() ? "DARK" : "BRIGHT");
    g_oled.showHumanDetected(g_pir.isHumanDetected());
    g_oled.showLedStatus(g_led.isOn(), g_led.currentBrightness());

    // DHT11 read (bonus)
    if (g_dht.read()) {
        g_oled.showTemperature(g_dht.temperature(), g_dht.humidity());
        g_web.setTemperature(g_dht.temperature());
        g_web.setHumidity(g_dht.humidity());
    }

    g_oled.refresh();
}
