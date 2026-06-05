#include "network/web_server.h"

WebServer::WebServer(WifiManager& wifi, ModeManager& modeMgr)
    : _wifi(wifi)
    , _modeMgr(modeMgr)
    , _temperature(0.0f)
    , _humidity(0.0f)
    , _has_dht(false)
{
}

void WebServer::begin() {
}

void WebServer::handleClient() {
}

void WebServer::setTemperature(float temp) {
    _temperature = temp;
    _has_dht = true;
}

void WebServer::setHumidity(float humi) {
    _humidity = humi;
    _has_dht = true;
}

void WebServer::_sendResponse(const String& html) {
    (void)html;
}

void WebServer::_handleRequest(const String& request) {
    (void)request;
}
