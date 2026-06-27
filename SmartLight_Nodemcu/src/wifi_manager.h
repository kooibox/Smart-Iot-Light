#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <ESP8266WiFi.h>

class WifiManager {
public:
    WifiManager();
    bool begin();
    bool connect(const char* ssid, const char* pass);
    bool isConnected() const;
    String localIP() const;
    // Maintain API compatibility with old SoftwareSerial-based class
    bool hasData() { return false; }
    String readAvailable() { return ""; }
    uint8_t readChar() { return 0; }
    void sendCommand(const char*, unsigned long = 3000) {}
    void sendRaw(const char*, unsigned long) {}
    bool waitResponse(const char*, unsigned long = 3000) { return true; }
    void clearBuffer() {}
    void hardReset() {}

private:
    bool _connected = false;
    String _ip;
};

#endif
