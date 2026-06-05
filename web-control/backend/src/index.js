/*
 *  IoT Smart Lighting — Backend API Server
 *
 *  为前端提供 REST API 和 WebSocket 实时推送
 *  连接 Arduino 设备或使用内置模拟器
 */

const express = require('express');
const cors = require('cors');
const http = require('http');
const { WebSocketServer } = require('ws');
const DeviceSimulator = require('./device/simulator');
const createApiRouter = require('./routes/api');

const PORT = process.env.PORT || 3001;
const WS_INTERVAL = 2000; /* WebSocket 推送间隔 (ms) */

/* 初始化设备 (当前使用模拟器，接入硬件后替换为 SerialPort 驱动) */
const device = new DeviceSimulator();
device.start();

/* 创建 Express 应用 */
const app = express();
app.use(cors());
app.use(express.json());

/* 挂载 API 路由 */
app.use('/api', createApiRouter(device));

/* 健康检查 */
app.get('/health', (_req, res) => {
    res.json({ status: 'ok', uptime: process.uptime() });
});

/* 创建 HTTP 服务器 */
const server = http.createServer(app);

/* WebSocket 实时推送 */
const wss = new WebSocketServer({ server, path: '/ws' });

wss.on('connection', (ws) => {
    console.log('[WS] 客户端已连接');

    /* 连接时立即推送当前状态 */
    ws.send(JSON.stringify({
        type: 'status',
        data: device.getStatus(),
        timestamp: Date.now(),
    }));

    ws.on('close', () => {
        console.log('[WS] 客户端已断开');
    });

    ws.on('error', (err) => {
        console.error('[WS] 错误:', err.message);
    });
});

/* 设备状态变更时推送给所有 WebSocket 客户端 */
const broadcast = () => {
    const message = JSON.stringify({
        type: 'status',
        data: device.getStatus(),
        timestamp: Date.now(),
    });

    wss.clients.forEach((client) => {
        if (client.readyState === 1) { /* WebSocket.OPEN */
            client.send(message);
        }
    });
};

setInterval(broadcast, WS_INTERVAL);

/* 启动服务器 */
server.listen(PORT, () => {
    console.log(`[Server] IoT SmartLight Backend 运行在 http://0.0.0.0:${PORT}`);
    console.log(`[Server] REST API:  http://0.0.0.0:${PORT}/api/status`);
    console.log(`[Server] WebSocket: ws://0.0.0.0:${PORT}/ws`);
});
