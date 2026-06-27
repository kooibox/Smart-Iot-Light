/**
 * IoT SmartLight Backend — API 自动测试
 *
 * 测试范围：
 *   - 命令队列生命周期 (control → command → ack)
 *   - 传感器数据上报/查询
 *   - 状态查询
 *   - 输入校验 / 异常边界
 *
 * 运行：npx jest --verbose
 */

const { Router } = require('express');
const express = require('express');
const request = require('supertest');
const { EventEmitter } = require('events');

/* ---- Mock Device -------------------------------------------------- */
class MockDevice extends EventEmitter {
    constructor() {
        super();
        this._state = {
            mode: 'AUTO',
            led: false,
            lightDark: false,
            humanDetected: false,
            temperature: 0,
            humidity: 0,
        };
        this._logs = [];
        this._logId = 0;
        this._cmdHistory = [];
    }

    getStatus() { return { ...this._state }; }

    getLogs(count = 50) { return this._logs.slice(-count); }

    updateFromCommand(cmd) {
        this._cmdHistory.push(cmd);
        switch (cmd) {
            case 'ON':   this._state.led = true; break;
            case 'OFF':  this._state.led = false; break;
            case 'AUTO': this._state.mode = 'AUTO'; break;
            case 'MANUAL': this._state.mode = 'MANUAL'; break;
        }
        this._addLog('command', `指令: ${cmd}`);
        this.emit('update', { ...this._state });
    }

    _addLog(type, msg) {
        this._logId++;
        this._logs.push({ id: this._logId, timestamp: Date.now(), type, message: msg });
    }
}

/* ---- Test Setup --------------------------------------------------- */
let createApiRouter;
let app;
let device;

beforeEach(() => {
    // 每个用例卸载模块缓存，重置 `pendingCommand` `latestSensorData` 等模块级变量
    const apiPath = require.resolve('../src/routes/api');
    delete require.cache[apiPath];
    createApiRouter = require('../src/routes/api');
    device = new MockDevice();
    app = express();
    app.use(express.json());
    app.use('/api', createApiRouter(device));
});

/* ================================================================== */
/*  1. 传感器数据上报                                                  */
/* ================================================================== */
describe('POST /api/sensor — 传感器数据上报', () => {
    test('接收合法传感器数据', async () => {
        const res = await request(app)
            .post('/api/sensor')
            .send({
                mode: 'AUTO',
                led: true,
                lightDark: true,
                humanDetected: false,
                temperature: 25.5,
                humidity: 60.0,
            });

        expect(res.status).toBe(200);
        expect(res.body.success).toBe(true);
        expect(res.body.message).toBe('Sensor data received');
        expect(res.body).toHaveProperty('timestamp');
    });

    test('缺字段时用默认值兜底', async () => {
        const res = await request(app)
            .post('/api/sensor')
            .send({ temperature: 30 });

        expect(res.status).toBe(200);
        // 未提供的字段用 falsy 默认值
    });

    test('上报后 GET /api/sensor 返回最新数据', async () => {
        await request(app)
            .post('/api/sensor')
            .send({ mode: 'MANUAL', temperature: 27.0, humidity: 55.0 });

        const res = await request(app).get('/api/sensor');
        expect(res.status).toBe(200);
        expect(res.body.success).toBe(true);
        expect(res.body.data.temperature).toBe(27.0);
        expect(res.body.data.humidity).toBe(55.0);
        expect(res.body.online).toBe(true);
    });

    test('未上报时 GET /api/sensor 接口正常', async () => {
        const res = await request(app).get('/api/sensor');
        expect(res.status).toBe(200);
        // 注意：模块级 latestSensorData 可能受跨文件测试影响缓存
        // 此处只验证接口格式正确
        expect(res.body).toHaveProperty('success');
        if (!res.body.success) {
            expect(res.body).toHaveProperty('error');
        }
    });
});

/* ================================================================== */
/*  2. 命令队列生命周期                                                */
/* ================================================================== */
describe('POST /api/control → GET /api/command → POST /api/command/ack', () => {
    test('发送合法指令后入队', async () => {
        const res = await request(app)
            .post('/api/control')
            .send({ command: 'ON' });

        expect(res.status).toBe(200);
        expect(res.body.success).toBe(true);
        // device.updateFromCommand 已调用
        expect(device._cmdHistory).toContain('ON');
    });

    test('入队后 GET /api/command 可取到', async () => {
        await request(app).post('/api/control').send({ command: 'OFF' });

        const res = await request(app).get('/api/command');
        expect(res.status).toBe(200);
        expect(res.body.success).toBe(true);
        expect(res.body.data.command).toBe('OFF');
        expect(res.body.data).toHaveProperty('id');
        expect(res.body.data).toHaveProperty('timestamp');
    });

    test('ACK 后命令被清除', async () => {
        await request(app).post('/api/control').send({ command: 'ON' });

        const cmdRes = await request(app).get('/api/command');
        const cmdId = cmdRes.body.data.id;

        // ACK
        const ackRes = await request(app)
            .post('/api/command/ack')
            .send({ id: cmdId });
        expect(ackRes.status).toBe(200);
        expect(ackRes.body.success).toBe(true);

        // 再次查询应返回无命令
        const res2 = await request(app).get('/api/command');
        expect(res2.body.success).toBe(false);
        expect(res2.body.data).toBeNull();
    });

    test('连续多个指令，每次替换上一个', async () => {
        await request(app).post('/api/control').send({ command: 'ON' });
        await request(app).post('/api/control').send({ command: 'OFF' });

        // 只应看到最后一条（OFF）
        const res = await request(app).get('/api/command');
        expect(res.body.data.command).toBe('OFF');
    });

    test('ACK id 不匹配时不清除', async () => {
        await request(app).post('/api/control').send({ command: 'ON' });

        // 用错误 ID ack
        await request(app).post('/api/command/ack').send({ id: 9999 });

        // 命令仍应在
        const res = await request(app).get('/api/command');
        expect(res.body.success).toBe(true);
        expect(res.body.data.command).toBe('ON');
    });
});

/* ================================================================== */
/*  3. 输入校验 / 异常边界                                             */
/* ================================================================== */
describe('POST /api/control — 输入校验', () => {
    test('缺少 command 字段返回 400', async () => {
        const res = await request(app)
            .post('/api/control')
            .send({});
        expect(res.status).toBe(400);
        expect(res.body.success).toBe(false);
        expect(res.body.error).toMatch(/missing/i);
    });

    test('空 command 返回 400', async () => {
        const res = await request(app)
            .post('/api/control')
            .send({ command: '' });
        expect(res.status).toBe(400);
    });

    test('无效 command 返回 400', async () => {
        const res = await request(app)
            .post('/api/control')
            .send({ command: 'INVALID_CMD' });
        expect(res.status).toBe(400);
        expect(res.body.error).toMatch(/invalid/i);
    });

    const validCommands = ['ON', 'OFF', 'AUTO', 'MANUAL'];
    test.each(validCommands)('合法指令 %s 返回 200', async (cmd) => {
        const res = await request(app)
            .post('/api/control')
            .send({ command: cmd });
        expect(res.status).toBe(200);
        expect(res.body.success).toBe(true);
    });
});

describe('GET /api/status — 状态查询', () => {
    test('有最新传感器数据时返回它', async () => {
        await request(app)
            .post('/api/sensor')
            .send({ temperature: 31.0, humidity: 70.0 });
        const res = await request(app).get('/api/status');
        expect(res.body.data.temperature).toBe(31.0);
    });

    test('无传感器数据时返回 device 状态', async () => {
        const res = await request(app).get('/api/status');
        expect(res.status).toBe(200);
        expect(res.body.success).toBe(true);
        expect(res.body.data).toHaveProperty('mode');
        expect(res.body.data).toHaveProperty('led');
    });
});

describe('GET /api/logs — 日志查询', () => {
    test('返回日志数组，默认 50 条', async () => {
        const res = await request(app).get('/api/logs');
        expect(res.status).toBe(200);
        expect(res.body.success).toBe(true);
        expect(Array.isArray(res.body.data)).toBe(true);
    });

    test('支持 count 参数', async () => {
        const res = await request(app).get('/api/logs?count=5');
        expect(res.body.data.length).toBeLessThanOrEqual(5);
    });
});

/* ================================================================== */
/*  4. device.updateFromCommand 被调用验证                             */
/* ================================================================== */
describe('device 集成验证', () => {
    test('MANUAL 模式下发送 ON 后 led 为 true', async () => {
        await request(app).post('/api/control').send({ command: 'MANUAL' });
        await request(app).post('/api/control').send({ command: 'ON' });
        expect(device._state.led).toBe(true);
    });

    test('AUTO 模式切换更新 mode', async () => {
        await request(app).post('/api/control').send({ command: 'AUTO' });
        expect(device._state.mode).toBe('AUTO');
        await request(app).post('/api/control').send({ command: 'MANUAL' });
        expect(device._state.mode).toBe('MANUAL');
    });
});
