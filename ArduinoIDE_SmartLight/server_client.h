#ifndef SERVER_CLIENT_H
#define SERVER_CLIENT_H

#include <Arduino.h>

class ServerClient {
public:
    ServerClient();
    void begin();
    void setHost(const char* host, int port);
    String sendData(const char* path, const String& json);
    String pollCommand();              /* 轮询待执行指令，返回命令名 */
    bool ackCommand(int id);           /* 确认指令已执行 */
    int  lastCommandId() const;        /* 最后取到的命令 ID */
    int  lastColorR() const { return _lastR; }
    int  lastColorG() const { return _lastG; }
    int  lastColorB() const { return _lastB; }
    bool isConnected();

private:
    String _host;
    int _port = 9119;
    int _lastCmdId = -1;       /* 最近轮询到的命令 ID */
    int _lastR = 255;
    int _lastG = 255;
    int _lastB = 255;
};

#endif
