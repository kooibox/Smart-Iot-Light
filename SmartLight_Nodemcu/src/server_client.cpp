#include "server_client.h"
#include "system_config.h"
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <ESP8266WiFi.h>

ServerClient::ServerClient() {
}

void ServerClient::begin() {
    DBG_PRINTLN(F("[SERVER] HTTP client mode"));
}

void ServerClient::setHost(const char* host, int port) {
    _host = host;
    _port = port;
}

String ServerClient::sendData(const char* path, const String& json) {
    if (WiFi.status() != WL_CONNECTED || _host.length() == 0) {
        DBG_PRINTLN(F("[SERVER] Skip: WiFi not connected or host not set"));
        return "";
    }

    String url = "http://";
    url += _host;
    url += ":";
    url += String(_port);
    url += path;

    DBG_PRINTLN(F("┌──────────────────────────────────────────"));
    DBG_PRINT(F("│ POST "));
    DBG_PRINTLN(url);
    DBG_PRINT(F("│ Body: "));
    DBG_PRINTLN(json);

    WiFiClient client;
    HTTPClient http;
    http.setTimeout(8000);
    http.begin(client, url);
    http.addHeader("Content-Type", "application/json");

    unsigned long t0 = millis();
    int code = http.POST(json);
    unsigned long t1 = millis();
    DBG_PRINT(F("│ HTTP "));
    DBG_PRINT(code);
    DBG_PRINT(F(" ("));
    DBG_PRINT(t1 - t0);
    DBG_PRINTLN(F("ms)"));

    String cmd;
    if (code == 200) {
        String resp = http.getString();
        DBG_PRINT(F("│ Response: "));
        DBG_PRINTLN(resp);

        // 解析 "cmd":"XXX" 字段
        int cmdPos = resp.indexOf("\"cmd\":\"");
        if (cmdPos >= 0) {
            cmdPos += 7;
            int cmdEnd = resp.indexOf('"', cmdPos);
            if (cmdEnd > cmdPos) {
                cmd = resp.substring(cmdPos, cmdEnd);
                DBG_PRINT(F("│ ★ Extracted cmd: \""));
                DBG_PRINT(cmd);
                DBG_PRINTLN(F("\""));
            }
        } else {
            DBG_PRINTLN(F("│ (no cmd in response)"));
        }
    } else if (code == -1) {
        DBG_PRINTLN(F("│ ✗ Connection failed / timeout"));
    } else {
        String err = http.errorToString(code);
        DBG_PRINT(F("│ ✗ Error: "));
        DBG_PRINTLN(err);
    }

    DBG_PRINTLN(F("└──────────────────────────────────────────"));

    http.end();
    return cmd;
}

/* 轮询待执行指令：GET /api/command
   返回格式如 {"success":true,"data":{"id":1,"command":"ON","timestamp":...}}
   若无指令返回空字符串 */
String ServerClient::pollCommand() {
    if (WiFi.status() != WL_CONNECTED || _host.length() == 0) return "";

    String url = "http://";
    url += _host;
    url += ":";
    url += String(_port);
    url += "/api/command";

    DBG_PRINTLN(F("┌─── Poll Command ───────────────────────"));
    DBG_PRINT(F("│ GET "));
    DBG_PRINTLN(url);

    WiFiClient client;
    HTTPClient http;
    http.setTimeout(5000);
    http.begin(client, url);

    int code = http.GET();
    DBG_PRINT(F("│ HTTP "));
    DBG_PRINTLN(code);

    String result;
    _lastCmdId = -1;
    if (code == 200) {
        String resp = http.getString();
        DBG_PRINT(F("│ Response: "));
        DBG_PRINTLN(resp);

        // 解析命令 ID: "id":数字
        int idPos = resp.indexOf("\"id\":");
        if (idPos >= 0) {
            idPos += 5;
            int idEnd = resp.indexOf(',', idPos);
            if (idEnd < 0) idEnd = resp.indexOf('}', idPos);
            if (idEnd > idPos) {
                String idStr = resp.substring(idPos, idEnd);
                idStr.trim();
                _lastCmdId = idStr.toInt();
                DBG_PRINT(F("│ ID: "));
                DBG_PRINTLN(_lastCmdId);
            }
        }

        // 解析命令名: 直接搜索 "command":"XXX"
        int keyPos = resp.indexOf("command");
        if (keyPos >= 0) {
            int colonPos = resp.indexOf(':', keyPos + 7);
            int q1 = resp.indexOf('"', colonPos + 1);
            int q2 = resp.indexOf('"', q1 + 1);
            if (q1 >= 0 && q2 > q1) {
                result = resp.substring(q1 + 1, q2);
                DBG_PRINT(F("│ ★ Command: \""));
                DBG_PRINT(result);
                DBG_PRINTLN(F("\""));
            }

            // 如果是 COLOR 命令，解析 RGB 值
            if (result == "COLOR") {
                auto parseField = [&](const char* field) -> int {
                    String f = "\"";
                    f += field;
                    f += "\":";
                    int p = resp.indexOf(f);
                    if (p < 0) return 255;
                    p += f.length();
                    int e = resp.indexOf(',', p);
                    if (e < 0) e = resp.indexOf('}', p);
                    if (e <= p) return 255;
                    String v = resp.substring(p, e);
                    v.trim();
                    return v.toInt();
                };
                _lastR = parseField("r");
                _lastG = parseField("g");
                _lastB = parseField("b");
                DBG_PRINT(F("│ ★ Color: RGB("));
                DBG_PRINT(_lastR);
                DBG_PRINT(F(","));
                DBG_PRINT(_lastG);
                DBG_PRINT(F(","));
                DBG_PRINT(_lastB);
                DBG_PRINTLN(F(")"));
            }
        } else {
            DBG_PRINTLN(F("│ (no pending command)"));
        }
    } else {
        DBG_PRINT(F("│ ✗ HTTP error: "));
        DBG_PRINTLN(code);
    }

    DBG_PRINTLN(F("└──────────────────────────────────────────"));
    http.end();
    return result;
}

int ServerClient::lastCommandId() const {
    return _lastCmdId;
}

/* 确认指令执行：POST /api/command/ack */
bool ServerClient::ackCommand(int id) {
    if (WiFi.status() != WL_CONNECTED || _host.length() == 0) return false;

    String url = "http://";
    url += _host;
    url += ":";
    url += String(_port);
    url += "/api/command/ack";

    String json = "{\"id\":";
    json += String(id);
    json += "}";

    DBG_PRINTLN(F("┌─── Ack Command ────────────────────────"));
    DBG_PRINT(F("│ POST "));
    DBG_PRINTLN(url);
    DBG_PRINT(F("│ Body: "));
    DBG_PRINTLN(json);

    WiFiClient client;
    HTTPClient http;
    http.setTimeout(5000);
    http.begin(client, url);
    http.addHeader("Content-Type", "application/json");

    int code = http.POST(json);
    DBG_PRINT(F("│ HTTP "));
    DBG_PRINTLN(code);

    bool ok = (code == 200);
    if (!ok) {
        DBG_PRINT(F("│ ✗ Ack failed: "));
        DBG_PRINTLN(code);
    } else {
        DBG_PRINTLN(F("│ ✓ Acknowledged"));
    }
    DBG_PRINTLN(F("└──────────────────────────────────────────"));

    http.end();
    return ok;
}

bool ServerClient::isConnected() {
    return WiFi.status() == WL_CONNECTED && _host.length() > 0;
}
