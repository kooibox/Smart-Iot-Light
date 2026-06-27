#include "network/server_client.h"

ServerClient::ServerClient()
    : _esp(PIN_ESP01_RX, PIN_ESP01_TX)
    , _connected(false)
    , _port(80)
{
}

void ServerClient::begin() {
    _esp.begin(ESP01_BAUD);
    _esp.setTimeout(1000);
    DBG_PRINTLN(F("[SERVER] ServerClient initialized"));
}

bool ServerClient::sendATCommand(const char* cmd, const char* expected, unsigned long timeout) {
    DBG_PRINT(F("[SERVER] AT: "));
    DBG_PRINTLN(cmd);

    _esp.println(cmd);

    unsigned long start = millis();
    while (millis() - start < timeout) {
        if (_esp.available()) {
            String response = _esp.readString();
            DBG_PRINT(F("[SERVER] Response: "));
            DBG_PRINTLN(response);

            if (response.indexOf(expected) >= 0) {
                return true;
            }
            if (response.indexOf("ERROR") >= 0 || response.indexOf("FAIL") >= 0) {
                return false;
            }
        }
    }
    return false;
}

String ServerClient::readResponse(unsigned long timeout) {
    String response = "";
    unsigned long start = millis();

    while (millis() - start < timeout) {
        if (_esp.available()) {
            char c = _esp.read();
            response += c;
            start = millis();
        }
    }
    return response;
}

bool ServerClient::connectToServer(const char* host, int port) {
    _host = host;
    _port = port;

    DBG_PRINT(F("[SERVER] Connecting to: "));
    DBG_PRINT(host);
    DBG_PRINT(F(":"));
    DBG_PRINTLN(port);

    String cmd = "AT+CIPSTART=\"TCP\",\"";
    cmd += host;
    cmd += "\",";
    cmd += String(port);

    if (sendATCommand(cmd.c_str(), "CONNECT", 10000)) {
        _connected = true;
        DBG_PRINTLN(F("[SERVER] Connected!"));
        return true;
    }

    DBG_PRINTLN(F("[SERVER] Connect failed!"));
    _connected = false;
    return false;
}

bool ServerClient::sendData(const char* path, const String& json) {
    if (!_connected) {
        DBG_PRINTLN(F("[SERVER] Not connected!"));
        return false;
    }

    String httpRequest = "POST ";
    httpRequest += path;
    httpRequest += " HTTP/1.1\r\n";
    httpRequest += "Host: ";
    httpRequest += _host;
    httpRequest += "\r\n";
    httpRequest += "Content-Type: application/json\r\n";
    httpRequest += "Content-Length: ";
    httpRequest += String(json.length());
    httpRequest += "\r\n";
    httpRequest += "Connection: close\r\n";
    httpRequest += "\r\n";
    httpRequest += json;

    String cmd = "AT+CIPSEND=";
    cmd += String(httpRequest.length());

    if (!sendATCommand(cmd.c_str(), ">", 5000)) {
        DBG_PRINTLN(F("[SERVER] Failed to start send"));
        return false;
    }

    _esp.print(httpRequest);

    _response = readResponse(5000);

    if (_response.indexOf("SEND OK") >= 0) {
        DBG_PRINTLN(F("[SERVER] Data sent!"));
        return true;
    }

    DBG_PRINTLN(F("[SERVER] Send failed!"));
    return false;
}

String ServerClient::getResponse() {
    return _response;
}

void ServerClient::disconnect() {
    if (_connected) {
        sendATCommand("AT+CIPCLOSE", "OK", 3000);
        _connected = false;
        DBG_PRINTLN(F("[SERVER] Disconnected"));
    }
}

bool ServerClient::isConnected() {
    return _connected;
}
