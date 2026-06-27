#ifndef NET_SERVER_CLIENT_H
#define NET_SERVER_CLIENT_H

#include <Arduino.h>
#include <SoftwareSerial.h>
#include "config/pin_config.h"
#include "config/system_config.h"

class ServerClient {
public:
    ServerClient();

    void begin();
    bool connectToServer(const char* host, int port);
    bool sendData(const char* path, const String& json);
    String getResponse();
    void disconnect();
    bool isConnected();

private:
    SoftwareSerial _esp;
    bool _connected;
    String _host;
    int _port;
    String _response;

    bool sendATCommand(const char* cmd, const char* expected = "OK", unsigned long timeout = 3000);
    String readResponse(unsigned long timeout = 3000);
};

#endif
