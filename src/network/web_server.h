#ifndef NET_WEB_SERVER_H
#define NET_WEB_SERVER_H

#include <Arduino.h>
#include "network/wifi_manager.h"
#include "application/mode_manager.h"

class WebServer {
public:
    WebServer(WifiManager& wifi, ModeManager& modeMgr);

    void begin();
    void handleClient();
    void setTemperature(float temp);
    void setHumidity(float humi);

private:
    void _sendResponse(const String& html);
    void _handleRequest(const String& request);

    WifiManager&    _wifi;
    ModeManager&    _modeMgr;
    float           _temperature;
    float           _humidity;
    bool            _has_dht;
};

#endif
