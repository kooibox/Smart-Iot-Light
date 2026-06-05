#ifndef NET_WIFI_MANAGER_H
#define NET_WIFI_MANAGER_H

#include <Arduino.h>
#include <SoftwareSerial.h>
#include "config/pin_config.h"
#include "config/system_config.h"

class WifiManager {
public:
    WifiManager();
    void begin();
    bool connect(const char* ssid, const char* password);
    bool isConnected() const;
    String localIP() const;
    void sendCommand(const char* cmd, unsigned long timeout = 3000);
    bool waitResponse(const char* expected, unsigned long timeout = 3000);
    void clearBuffer();

private:
    SoftwareSerial _esp;
    bool _connected;
    String _ip;
};

#endif
