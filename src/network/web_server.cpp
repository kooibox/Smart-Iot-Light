/*
 * @file    web_server.cpp
 * @brief   HTTP 网页服务器实现 — ESP-01 AT 指令 TCP Server
 *
 * 接口说明：
 *   GET  /status   → 返回 JSON 状态 (传感器 + LED + 模式)
 *   POST /control  → 发送控制指令 (ON/OFF/AUTO/MANUAL)
 *
 * ESP-01 作为 TCP Server (port 80)，Arduino 通过 SoftwareSerial 转发。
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

/* 初始化：启动 TCP 服务器 --------------------------------------------------*/
void WebServer::begin() {
    /* 启用多连接模式 */
    _wifi.sendCommand("AT+CIPMUX=1");
    _wifi.waitResponse("OK", 2000);

    /* 在 port 80 启动 TCP 服务器 */
    _wifi.sendCommand("AT+CIPSERVER=1,80");
    _wifi.waitResponse("OK", 2000);

    Serial.println(F("[WEB] TCP Server started on port 80"));
}

/* 处理客户端请求 -----------------------------------------------------------*/
void WebServer::handleClient() {
    if (!_wifi.hasData()) {
        return;
    }

    String data = _wifi.readAvailable();
    if (data.length() == 0) {
        return;
    }

    /* 检测新连接: +IPD,id,len:... */
    if (data.indexOf("+IPD,") >= 0) {
        _parseRequest(data);
    }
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

/* 解析并处理 HTTP 请求 ----------------------------------------------------*/
void WebServer::_parseRequest(const String& data) {
    /* 提取 connection id */
    int ipdIdx = data.indexOf("+IPD,");
    if (ipdIdx < 0) return;

    int comma1 = data.indexOf(',', ipdIdx + 5);
    if (comma1 < 0) return;
    String connId = data.substring(ipdIdx + 5, comma1);

    /* 提取请求内容 (跳过 +IPD,id,len:) */
    int colonIdx = data.indexOf(':', comma1);
    if (colonIdx < 0) return;
    String request = data.substring(colonIdx + 1);
    request.trim();

    /* 打印调试信息 */
    Serial.print(F("[WEB] Request from conn "));
    Serial.print(connId);
    Serial.print(F(": "));
    Serial.println(request.substring(0, 80));

    /* 路由处理 */
    if (request.startsWith("GET /status")) {
        _handleStatus(connId);
    } else if (request.startsWith("POST /control")) {
        _handleControl(connId, request);
    } else if (request.startsWith("GET /")) {
        /* 默认路由: 返回简洁信息 */
        _handleDefault(connId);
    } else {
        _send404(connId);
    }
}

/* 处理 GET /status --------------------------------------------------------*/
void WebServer::_handleStatus(const String& connId) {
    String json = "{";
    json += "\"mode\":\"";
    json += (_modeMgr.currentMode() == SystemMode::AUTO) ? "AUTO" : "MANUAL";
    json += "\",";
    json += "\"led\":";
    json += _modeMgr.ledController().isOn() ? "true" : "false";
    json += ",";
    json += "\"lightDark\":";
    json += _modeMgr.lightSensor().isDark() ? "true" : "false";
    json += ",";
    json += "\"humanDetected\":";
    json += _modeMgr.pirSensor().isHumanDetected() ? "true" : "false";
    json += ",";
    json += "\"temperature\":";
    json += String(_temperature, 1);
    json += ",";
    json += "\"humidity\":";
    json += String(_humidity, 1);
    json += "}";

    _sendJson(connId, 200, json);
}

/* 处理 POST /control ------------------------------------------------------*/
void WebServer::_handleControl(const String& connId, const String& request) {
    /* 提取 JSON body */
    int bodyStart = request.indexOf('{');
    int bodyEnd = request.lastIndexOf('}');
    if (bodyStart < 0 || bodyEnd < 0) {
        _sendJson(connId, 400, "{\"error\":\"Invalid JSON\"}");
        return;
    }
    String body = request.substring(bodyStart, bodyEnd + 1);

    /* 解析 command 字段 */
    int cmdIdx = body.indexOf("\"command\"");
    if (cmdIdx < 0) {
        _sendJson(connId, 400, "{\"error\":\"Missing command\"}");
        return;
    }

    int colonIdx = body.indexOf(':', cmdIdx);
    int quoteStart = body.indexOf('"', colonIdx + 1);
    int quoteEnd = body.indexOf('"', quoteStart + 1);
    if (quoteStart < 0 || quoteEnd < 0) {
        _sendJson(connId, 400, "{\"error\":\"Invalid command format\"}");
        return;
    }

    String command = body.substring(quoteStart + 1, quoteEnd);
    command.trim();

    /* 执行指令 */
    bool success = false;
    if (command == "ON") {
        _modeMgr.setMode(SystemMode::MANUAL);
        _modeMgr.manualLedOn();
        success = true;
    } else if (command == "OFF") {
        _modeMgr.setMode(SystemMode::MANUAL);
        _modeMgr.manualLedOff();
        success = true;
    } else if (command == "AUTO") {
        _modeMgr.setMode(SystemMode::AUTO);
        success = true;
    } else if (command == "MANUAL") {
        _modeMgr.setMode(SystemMode::MANUAL);
        success = true;
    }

    if (success) {
        /* 返回更新后的状态 */
        _handleStatus(connId);
    } else {
        _sendJson(connId, 400, "{\"error\":\"Invalid command\"}");
    }
}

/* 处理默认路由 ------------------------------------------------------------*/
void WebServer::_handleDefault(const String& connId) {
    String json = "{\"device\":\"IoT SmartLight\",\"status\":\"online\"}";
    _sendJson(connId, 200, json);
}

/* 发送 404 ----------------------------------------------------------------*/
void WebServer::_send404(const String& connId) {
    _sendJson(connId, 404, "{\"error\":\"Not Found\"}");
}

/* 发送 JSON 响应 ----------------------------------------------------------*/
void WebServer::_sendJson(const String& connId, int code, const String& json) {
    String status;
    switch (code) {
        case 200: status = "OK"; break;
        case 400: status = "Bad Request"; break;
        case 404: status = "Not Found"; break;
        default:  status = "OK"; break;
    }

    /* 构建 HTTP 响应 */
    String response = "HTTP/1.1 ";
    response += String(code) + " " + status + "\r\n";
    response += "Content-Type: application/json\r\n";
    response += "Access-Control-Allow-Origin: *\r\n";
    response += "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n";
    response += "Access-Control-Allow-Headers: Content-Type\r\n";
    response += "Connection: close\r\n";
    response += "Content-Length: " + String(json.length()) + "\r\n";
    response += "\r\n";
    response += json;

    /* 通过 AT+CIPSEND 发送 */
    _sendData(connId, response);
}

/* 通过 AT+CIPSEND 发送数据 ------------------------------------------------*/
void WebServer::_sendData(const String& connId, const String& data) {
    String cmd = "AT+CIPSEND=";
    cmd += connId + "," + String(data.length());

    _wifi.sendCommand(cmd.c_str());
    _wifi.waitResponse(">", 2000);

    _wifi.sendRaw(data.c_str(), data.length());
    _wifi.waitResponse("SEND OK", 3000);

    /* 关闭连接 */
    String closeCmd = "AT+CIPCLOSE=" + connId;
    _wifi.sendCommand(closeCmd.c_str());
    _wifi.waitResponse("OK", 1000);
}
