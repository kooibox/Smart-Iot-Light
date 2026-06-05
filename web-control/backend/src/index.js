const express = require('express');
const cors = require('cors');
const http = require('http');
const { WebSocketServer } = require('ws');
const RealDevice = require('./device/real_device');
const createApiRouter = require('./routes/api');

const PORT = process.env.PORT || 3001;
const WS_INTERVAL = 2000;
const ARDUINO_URL = process.env.ARDUINO_URL || 'http://192.168.4.1';

const device = new RealDevice({ arduinoUrl: ARDUINO_URL });
device.start();

const app = express();
app.use(cors());
app.use(express.json());

app.use('/api', createApiRouter(device));

app.get('/health', (_req, res) => {
    res.json({ status: 'ok', uptime: process.uptime() });
});

const server = http.createServer(app);
const wss = new WebSocketServer({ server, path: '/ws' });

wss.on('connection', (ws) => {
    console.log('[WS] 客户端已连接');

    /* 发送当前状态 */
    ws.send(JSON.stringify({
        type: 'status',
        data: device.getStatus(),
        timestamp: Date.now(),
    }));

    /* 发送最近日志 */
    const recentLogs = device.getLogs(30);
    ws.send(JSON.stringify({
        type: 'logs-init',
        data: recentLogs,
    }));

    ws.on('close', () => {
        console.log('[WS] 客户端已断开');
    });

    ws.on('error', (err) => {
        console.error('[WS] 错误:', err.message);
    });
});

/* 广播状态 */
const broadcast = () => {
    const message = JSON.stringify({
        type: 'status',
        data: device.getStatus(),
        timestamp: Date.now(),
    });

    wss.clients.forEach((client) => {
        if (client.readyState === 1) {
            client.send(message);
        }
    });
};

setInterval(broadcast, WS_INTERVAL);

/* 转发设备日志到 WebSocket */
device.on('log', (entry) => {
    const message = JSON.stringify({
        type: 'log',
        data: entry,
    });
    wss.clients.forEach((client) => {
        if (client.readyState === 1) {
            client.send(message);
        }
    });
});

server.listen(PORT, () => {
    console.log(`[Server] IoT SmartLight Backend 运行在 http://0.0.0.0:${PORT}`);
    console.log(`[Server] REST API:  http://0.0.0.0:${PORT}/api/status`);
    console.log(`[Server] WebSocket: ws://0.0.0.0:${PORT}/ws`);
});
