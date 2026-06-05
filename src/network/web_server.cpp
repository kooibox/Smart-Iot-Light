/*
 * @file    web_server.cpp
 * @brief   简易 HTTP 网页服务器实现 (骨架代码，对接 ESP-01 AT 后完善)
 */

#include "network/web_server.h"

/* 构造函数 -----------------------------------------------------------------*/
WebServer::WebServer(WifiManager& wifi, ModeManager& modeMgr)
    : _wifi(wifi)
    , _modeMgr(modeMgr)
    , _temperature(0.0f)
    , _humidity(0.0f)
    , _has_dht(false)
{
}

/* 初始化 -------------------------------------------------------------------*/
void WebServer::begin() {
    /* TODO: 启动 TCP 服务器
     *   AT+CIPMUX=1
     *   AT+CIPSERVER=1,80
     */
}

/* 处理客户端请求 -----------------------------------------------------------*/
void WebServer::handleClient() {
    /* TODO: 接收 HTTP 请求并路由
     *   解析 GET 参数:
     *     /?cmd=ON     → 开灯
     *     /?cmd=OFF    → 关灯
     *     /?cmd=AUTO   → 切换自动模式
     *   返回 HTML 控制页面
     */
}

/* 设置温度值 ---------------------------------------------------------------*/
void WebServer::setTemperature(float temp) {
    _temperature = temp;
    _has_dht = true;
}

/* 设置湿度值 ---------------------------------------------------------------*/
void WebServer::setHumidity(float humi) {
    _humidity = humi;
    _has_dht = true;
}

/* 发送 HTTP 响应 -----------------------------------------------------------*/
void WebServer::_sendResponse(const String& html) {
    (void)html;
}

/* 解析并处理 HTTP 请求 ----------------------------------------------------*/
void WebServer::_handleRequest(const String& request) {
    (void)request;
}
