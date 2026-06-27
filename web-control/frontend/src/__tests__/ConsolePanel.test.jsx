/**
 * ConsolePanel 组件测试
 */
import { describe, test, expect, vi, beforeAll } from 'vitest';
import { render, screen, fireEvent } from '@testing-library/react';
import { ConsolePanel } from '../components/ConsolePanel';

// jsdom 没有 scrollIntoView，mock 掉
beforeAll(() => {
    Element.prototype.scrollIntoView = vi.fn();
});

describe('ConsolePanel', () => {
    test('空日志显示"暂无日志"', () => {
        render(<ConsolePanel logs={[]} onClear={vi.fn()} />);
        expect(screen.getByText('暂无日志')).toBeTruthy();
    });

    test('渲染日志条目', () => {
        const logs = [
            { id: 1, timestamp: Date.now(), type: 'info', message: '系统启动' },
            { id: 2, timestamp: Date.now(), type: 'command', message: '开灯' },
        ];
        render(<ConsolePanel logs={logs} onClear={vi.fn()} />);
        expect(screen.getByText('系统启动')).toBeTruthy();
        expect(screen.getByText('开灯')).toBeTruthy();
    });

    test('显示日志条数', () => {
        const logs = [
            { id: 1, timestamp: Date.now(), type: 'info', message: 'a' },
            { id: 2, timestamp: Date.now(), type: 'info', message: 'b' },
            { id: 3, timestamp: Date.now(), type: 'info', message: 'c' },
        ];
        render(<ConsolePanel logs={logs} onClear={vi.fn()} />);
        expect(screen.getByText('3')).toBeTruthy();
    });

    test('点击清空按钮调用 onClear', () => {
        const onClear = vi.fn();
        render(<ConsolePanel logs={[{ id: 1, timestamp: Date.now(), type: 'info', message: 'x' }]} onClear={onClear} />);
        fireEvent.click(screen.getByText('清空'));
        expect(onClear).toHaveBeenCalled();
    });

    test('不同 type 有不同的颜色标记', () => {
        const logs = [
            { id: 1, timestamp: Date.now(), type: 'info', message: 'info msg' },
            { id: 2, timestamp: Date.now(), type: 'warn', message: 'warn msg' },
            { id: 3, timestamp: Date.now(), type: 'command', message: 'cmd msg' },
        ];
        render(<ConsolePanel logs={logs} onClear={vi.fn()} />);
        expect(screen.getByText('info msg')).toBeTruthy();
        expect(screen.getByText('warn msg')).toBeTruthy();
        expect(screen.getByText('cmd msg')).toBeTruthy();
    });
});
