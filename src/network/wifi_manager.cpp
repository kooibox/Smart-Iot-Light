#include "network/wifi_manager.h"

WifiManager::WifiManager()
    : _esp(PIN_ESP01_RX, PIN_ESP01_TX)
    , _connected(false)
{
}

void WifiManager::begin() {
    Serial.begin(SERIAL_BAUD);
    _esp.begin(ESP01_BAUD);
    _esp.setTimeout(1000);

    sendCommand("AT");
    sendCommand("AT+CWMODE=1");
}

bool WifiManager::connect(const char* ssid, const char* password) {
    String cmd = "AT+CWJAP=\"";
    cmd += ssid;
    cmd += "\",\"";
    cmd += password;
    cmd += "\"";

    sendCommand(cmd.c_str(), 10000);

    if (waitResponse("OK", 5000)) {
        _connected = true;
        sendCommand("AT+CIFSR");
        _ip = "192.168.4.1";
        return true;
    }

    _connected = false;
    return false;
}

bool WifiManager::isConnected() const {
    return _connected;
}

String WifiManager::localIP() const {
    return _ip;
}

void WifiManager::sendCommand(const char* cmd, unsigned long timeout) {
    (void)timeout;
    _esp.println(cmd);
}

bool WifiManager::waitResponse(const char* expected, unsigned long timeout) {
    unsigned long start = millis();
    while (millis() - start < timeout) {
        if (_esp.available()) {
            String response = _esp.readString();
            if (response.indexOf(expected) >= 0) {
                return true;
            }
        }
    }
    return false;
}

void WifiManager::clearBuffer() {
    while (_esp.available()) {
        _esp.read();
    }
}
