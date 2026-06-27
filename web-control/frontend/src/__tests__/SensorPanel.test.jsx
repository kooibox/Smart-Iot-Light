/**
 * SensorPanel 组件测试
 */
import { describe, test, expect } from 'vitest';
import { render, screen } from '@testing-library/react';
import { SensorPanel } from '../components/SensorPanel';

describe('SensorPanel', () => {
    test('显示温度', () => {
        render(<SensorPanel temperature={25.5} humidity={60.0} />);
        expect(screen.getByText(/25\.5/)).toBeTruthy();
    });

    test('显示湿度', () => {
        render(<SensorPanel temperature={25.5} humidity={60.0} />);
        expect(screen.getByText(/60\.0/)).toBeTruthy();
    });

    test('无数据时显示 --', () => {
        render(<SensorPanel temperature={0} humidity={0} />);
        const dashes = screen.getAllByText('--');
        expect(dashes.length).toBeGreaterThanOrEqual(2);
    });

    test('无数据时显示"等待数据"（温度/湿度各一项）', () => {
        render(<SensorPanel temperature={0} humidity={0} />);
        const labels = screen.getAllByText('等待数据');
        expect(labels.length).toBe(2); // 温度 + 湿度 各一个
    });

    test('有数据时显示"实际监测"和"相对湿度"', () => {
        render(<SensorPanel temperature={22.0} humidity={55.0} />);
        expect(screen.getByText('实际监测')).toBeTruthy();
        expect(screen.getByText('相对湿度')).toBeTruthy();
    });

    test('温度含单位 °C', () => {
        render(<SensorPanel temperature={30.0} humidity={50.0} />);
        expect(screen.getByText('°C')).toBeTruthy();
    });

    test('湿度含单位 %', () => {
        render(<SensorPanel temperature={30.0} humidity={50.0} />);
        expect(screen.getByText('%')).toBeTruthy();
    });
});
