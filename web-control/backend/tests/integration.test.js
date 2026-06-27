/**
 * 端到端集成测试 — 模拟 NodeMCU → Server 完整数据流
 *
 * 场景：网页下发指令 → 服务器队列 → NodeMCU 轮询 → 执行 → ACK
 *
 * 运行：npx jest --verbose
 */
const express = require('express');
const request = require('supertest');
const http = require('http');
const { EventEmitter } = require('events');

class MockDevice extends EventEmitter {
    constructor() {
        super();
        this._state = { mode: 'AUTO', led: false, lightDark: false, humanDetected: false, temperature: 0, humidity: 0 };
        this._cmdHistory = [];
    }
    getStatus() { return { ...this._state }; }
    getLogs() { return []; }
    updateFromCommand(cmd) {
        this._cmdHistory.push(cmd);
        if (cmd === 'ON') this._state.led = true;
        if (cmd === 'OFF') this._state.led = false;
        if (cmd === 'AUTO') this._state.mode = 'AUTO';
        if (cmd === 'MANUAL') this._state.mode = 'MANUAL';
        this.emit('update', { ...this._state });
    }
}

describe('Full Pipeline: Web → Server → NodeMCU', () => {
    let app, device, server;
    const createApiRouter = require('../src/routes/api');

    beforeAll((done) => {
        device = new MockDevice();
        app = express();
        app.use(express.json());
        app.use('/api', createApiRouter(device));
        server = http.createServer(app);
        server.listen(0, done); // random port
    });

    afterAll((done) => {
        server.close(done);
    });

    /** 获取服务器实际端口 */
    function base() {
        return `http://127.0.0.1:${server.address().port}`;
    }

    /** 模拟 NodeMCU 的轮询 + ACK 行为 */
    async function nodeMcuPollAndExecute() {
        // GET /api/command
        const cmdRes = await request(app).get('/api/command');
        if (!cmdRes.body.success || !cmdRes.body.data) return null;

        const { id, command } = cmdRes.body.data;

        // 模拟 "执行命令"
        device.updateFromCommand(command);

        // ACK
        await request(app)
            .post('/api/command/ack')
            .send({ id });

        return command;
    }

    /* ============================================================== */
    test('完整流：网页发 ON → NodeMCU 轮询 → 执行 → ACK', async () => {
        // Step 1: Web 端发指令
        const controlRes = await request(app)
            .post('/api/control')
            .send({ command: 'ON' });
        expect(controlRes.status).toBe(200);

        // Step 2: NodeMCU 轮询
        const cmd = await nodeMcuPollAndExecute();
        expect(cmd).toBe('ON');

        // Step 3: ACK 后命令清除
        const res = await request(app).get('/api/command');
        expect(res.body.success).toBe(false);
    });

    test('完整流：网页发 OFF → NodeMCU 轮询 → 执行 → ACK', async () => {
        await request(app).post('/api/control').send({ command: 'OFF' });

        const cmd = await nodeMcuPollAndExecute();
        expect(cmd).toBe('OFF');

        const res = await request(app).get('/api/command');
        expect(res.body.success).toBe(false);
    });

    test('完整流：网页发 AUTO/MANUAL → 轮询 → 执行', async () => {
        // MANUAL
        await request(app).post('/api/control').send({ command: 'MANUAL' });
        expect(await nodeMcuPollAndExecute()).toBe('MANUAL');

        // AUTO
        await request(app).post('/api/control').send({ command: 'AUTO' });
        expect(await nodeMcuPollAndExecute()).toBe('AUTO');
    });

    test('NodeMCU 上报传感器 + 轮询命令并行工作', async () => {
        // 上报
        await request(app).post('/api/sensor').send({
            mode: 'MANUAL', temperature: 28.0, humidity: 65.0,
        });

        // 发指令
        await request(app).post('/api/control').send({ command: 'ON' });

        // 确认指令和传感器数据共存
        const cmdRes = await request(app).get('/api/command');
        expect(cmdRes.body.data.command).toBe('ON');

        const sensorRes = await request(app).get('/api/sensor');
        expect(sensorRes.body.data.temperature).toBe(28.0);
    });

    test('NodeMCU 同时发多条指令轮流处理', async () => {
        // 模拟网页连续点击（后端只保留最后一条）
        await request(app).post('/api/control').send({ command: 'ON' });
        await request(app).post('/api/control').send({ command: 'OFF' });
        await request(app).post('/api/control').send({ command: 'ON' });

        // NodeMCU 只取到最新的 ON
        const cmd = await nodeMcuPollAndExecute();
        expect(cmd).toBe('ON');
    });

    test('传感器上报后 /api/status 返回最新数据', async () => {
        await request(app).post('/api/sensor').send({
            mode: 'AUTO', led: true, temperature: 32.0,
        });

        const statusRes = await request(app).get('/api/status');
        expect(statusRes.body.data.temperature).toBe(32.0);
        expect(statusRes.body.data.led).toBe(true);
    });

    test('不合法 command 不影响已有命令队列', async () => {
        // 先发一个合法指令
        await request(app).post('/api/control').send({ command: 'ON' });

        // 再发非法指令
        await request(app).post('/api/control').send({ command: 'BOGUS' });

        // 合法指令应该还在
        const cmdRes = await request(app).get('/api/command');
        // 注意：后端当前实现是非法指令不覆盖 pendingCommand
        expect(cmdRes.body.data.command).toBe('ON');
    });
});
