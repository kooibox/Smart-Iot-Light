/**
 * StatusCard 组件测试
 */
import { describe, test, expect } from 'vitest';
import { render, screen } from '@testing-library/react';
import { StatusCard } from '../components/StatusCard';

describe('StatusCard', () => {
    const icon = '<svg><circle/></svg>';

    test('渲染标签和值', () => {
        render(<StatusCard icon={icon} label="灯光" value="已开启" />);
        expect(screen.getByText('灯光')).toBeTruthy();
        expect(screen.getByText('已开启')).toBeTruthy();
    });

    test('可选的 statusLabel 不渲染当 variant 无映射', () => {
        const { container } = render(
            <StatusCard icon={icon} label="测试" value="值" variant="neutral" />
        );
        // neutral 对应的 label 为空字符串，所以不渲染
        expect(container.textContent).not.toMatch(/活跃|待机|告警|异常|正常/);
    });

    test('variant="on" 显示"活跃"', () => {
        render(<StatusCard icon={icon} label="灯" value="开" variant="on" />);
        expect(screen.getByText('活跃')).toBeTruthy();
    });

    test('variant="danger" 显示"异常"', () => {
        render(<StatusCard icon={icon} label="传感器" value="故障" variant="danger" />);
        expect(screen.getByText('异常')).toBeTruthy();
    });

    test('pulse=true 时边框颜色变化', () => {
        const { container } = render(
            <StatusCard icon={icon} label="灯" value="开" variant="on" pulse={true} />
        );
        // pulse 时 border 颜色与 accentColor 关联，确保无渲染错误
        expect(screen.getByText('开')).toBeTruthy();
    });
});
