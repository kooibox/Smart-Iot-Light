#include "wifi_manager.h"
#include "system_config.h"

WifiManager::WifiManager() {
}

bool WifiManager::begin() {
    DBG_PRINTLN(F("[WIFI] ESP8266 native mode"));
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    return true;
}

bool WifiManager::connect(const char* ssid, const char* pass) {
    DBG_PRINT(F("[WIFI] Connecting to: "));
    DBG_PRINT(ssid);
    DBG_PRINTLN(F("..."));

    WiFi.begin(ssid, pass);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        DBG_PRINT('.');
        if (millis() - start > 20000) {
            DBG_PRINTLN(F("\n[WIFI] FAIL"));
            return false;
        }
    }
    DBG_PRINTLN(F(" OK!"));

    _ip = WiFi.localIP().toString();
    DBG_PRINT(F("[WIFI] IP: "));
    DBG_PRINTLN(_ip);

    _connected = true;
    return true;
}

bool WifiManager::isConnected() const {
    return _connected && WiFi.status() == WL_CONNECTED;
}

String WifiManager::localIP() const {
    return _ip;
}
