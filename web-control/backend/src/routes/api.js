const { Router } = require('express');

function createApiRouter(device) {
    const router = Router();

    router.get('/status', (_req, res) => {
        res.json({
            success: true,
            data: device.getStatus(),
            timestamp: Date.now(),
        });
    });

    router.get('/logs', (req, res) => {
        const count = parseInt(req.query.count) || 50;
        res.json({
            success: true,
            data: device.getLogs(count),
        });
    });

    router.post('/control', (req, res) => {
        const { command } = req.body;

        if (!command) {
            return res.status(400).json({
                success: false,
                error: '缺少指令参数 command',
            });
        }

        const validCommands = ['ON', 'OFF', 'AUTO', 'MANUAL'];
        if (!validCommands.includes(command)) {
            return res.status(400).json({
                success: false,
                error: `无效指令: ${command}，有效值: ${validCommands.join(', ')}`,
            });
        }

        const ok = device.executeCommand(command);
        if (!ok) {
            return res.status(400).json({
                success: false,
                error: '指令执行失败',
            });
        }

        res.json({
            success: true,
            data: device.getStatus(),
            timestamp: Date.now(),
        });
    });

    return router;
}

module.exports = createApiRouter;
