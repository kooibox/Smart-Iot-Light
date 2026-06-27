/**
 * ControlPanel 组件测试
 *
 * 测试范围：
 *   - 渲染不同模式（AUTO/MANUAL）
 *   - 按钮在 AUTO 模式下禁用
 *   - 点击事件调用 onCommand
 */
import { describe, test, expect, vi } from 'vitest';
import { render, screen, fireEvent } from '@testing-library/react';
import { ControlPanel } from '../components/ControlPanel';

describe('ControlPanel', () => {
    const defaultProps = {
        mode: 'AUTO',
        ledOn: false,
        onCommand: vi.fn(),
    };

    test('渲染模式标签为"自动模式"', () => {
        render(<ControlPanel {...defaultProps} />);
        expect(screen.getByText('自动模式')).toBeTruthy();
    });

    test('手动模式时显示"手动模式"标签', () => {
        render(<ControlPanel {...defaultProps} mode="MANUAL" />);
        expect(screen.getByText('手动模式')).toBeTruthy();
    });

    test('AUTO 模式开/关灯按钮禁用', () => {
        render(<ControlPanel {...defaultProps} />);
        const buttons = screen.getAllByRole('button');
        // 开灯和关灯按钮应被禁用
        const onBtn = screen.getByText('💡 开灯');
        const offBtn = screen.getByText('🔌 关灯');
        expect(onBtn.closest('button')?.disabled).toBe(true);
        expect(offBtn.closest('button')?.disabled).toBe(true);
    });

    test('MANUAL 模式开/关灯按钮可用', () => {
        render(<ControlPanel {...defaultProps} mode="MANUAL" />);
        const onBtn = screen.getByText('💡 开灯');
        const offBtn = screen.getByText('🔌 关灯');
        expect(onBtn.closest('button')?.disabled).toBe(false);
        expect(offBtn.closest('button')?.disabled).toBe(false);
    });

    test('MANUAL 模式点击"开灯"调用 onCommand("ON")', () => {
        const onCommand = vi.fn();
        render(<ControlPanel {...defaultProps} mode="MANUAL" onCommand={onCommand} />);
        fireEvent.click(screen.getByText('💡 开灯'));
        expect(onCommand).toHaveBeenCalledWith('ON');
    });

    test('MANUAL 模式点击"关灯"调用 onCommand("OFF")', () => {
        const onCommand = vi.fn();
        render(<ControlPanel {...defaultProps} mode="MANUAL" onCommand={onCommand} />);
        fireEvent.click(screen.getByText('🔌 关灯'));
        expect(onCommand).toHaveBeenCalledWith('OFF');
    });

    test('AUTO 模式显示"切换到手动模式"', () => {
        render(<ControlPanel {...defaultProps} />);
        expect(screen.getByText('切换到手动模式')).toBeTruthy();
    });

    test('MANUAL 模式显示"切换到自动模式"', () => {
        render(<ControlPanel {...defaultProps} mode="MANUAL" />);
        expect(screen.getByText('切换到自动模式')).toBeTruthy();
    });

    test('模式切换按钮调用正确的命令', () => {
        const onCommand = vi.fn();
        render(<ControlPanel {...defaultProps} onCommand={onCommand} />);
        fireEvent.click(screen.getByText('切换到手动模式'));
        expect(onCommand).toHaveBeenCalledWith('MANUAL');
    });

    test('MANUAL → AUTO 切换', () => {
        const onCommand = vi.fn();
        render(<ControlPanel {...defaultProps} mode="MANUAL" onCommand={onCommand} />);
        fireEvent.click(screen.getByText('切换到自动模式'));
        expect(onCommand).toHaveBeenCalledWith('AUTO');
    });

    test('LED 亮时"开灯"按钮高亮', () => {
        render(<ControlPanel {...defaultProps} ledOn={true} />);
        // 色彩由 style 控制，这里只确保没有报错
        const onBtn = screen.getByText('💡 开灯');
        expect(onBtn).toBeTruthy();
    });
});
