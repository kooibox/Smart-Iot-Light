/*
 * @file    web_server.h
 * @brief   简易 HTTP 网页服务器 (基于 ESP-01 AT 指令)
 */

#ifndef NET_WEB_SERVER_H
#define NET_WEB_SERVER_H

#include <Arduino.h>
#include "network/wifi_manager.h"
#include "application/mode_manager.h"

/* 网页服务器类 -------------------------------------------------------------*/
class WebServer {
public:
    WebServer(WifiManager& wifi, ModeManager& modeMgr);

    void begin();
    void handleClient();           /* 处理 HTTP 请求                          */
    void setTemperature(float temp); /* 设置温度显示                          */
    void setHumidity(float humi);  /* 设置湿度显示                           */

private:
    void _parseRequest(const String& data);
    void _handleStatus(const String& connId);
    void _handleControl(const String& connId, const String& request);
    void _handleDefault(const String& connId);
    void _send404(const String& connId);
    void _sendJson(const String& connId, int code, const String& json);
    void _sendData(const String& connId, const String& data);

    WifiManager& _wifi;     /* WiFi 管理器引用                               */
    ModeManager& _modeMgr;  /* 模式管理器引用                                */
    float _temperature;     /* 温度值                                         */
    float _humidity;        /* 湿度值                                         */
    bool  _has_dht;         /* 是否有 DHT11 数据                              */
};

#endif /* NET_WEB_SERVER_H */
