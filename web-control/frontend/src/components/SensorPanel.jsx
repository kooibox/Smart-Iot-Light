export function SensorPanel({ temperature, humidity }) {
    const hasData = temperature > 0 || humidity > 0;

    return (
        <div
            className="card-enter"
            style={{
                background: 'var(--bg-card)',
                border: '1px solid var(--border)',
                borderRadius: 'var(--radius-lg)',
                padding: 'clamp(1rem, 2vw, 1.5rem)',
            }}
        >
            {/* 标题 */}
            <div
                style={{
                    fontFamily: 'var(--font-display)',
                    fontWeight: 700,
                    fontSize: 'clamp(1rem, 2vw, 1.25rem)',
                    marginBottom: 'clamp(0.75rem, 1.5vw, 1rem)',
                    color: 'var(--fg-primary)',
                }}
            >
                环境数据
            </div>

            {/* 温湿度显示 */}
            <div
                style={{
                    display: 'grid',
                    gridTemplateColumns: '1fr 1fr',
                    gap: 'clamp(0.5rem, 1vw, 0.75rem)',
                }}
            >
                {/* 温度 */}
                <div
                    style={{
                        background: 'var(--bg-elevated)',
                        borderRadius: 'var(--radius-md)',
                        padding: 'clamp(0.75rem, 1.5vw, 1rem)',
                        textAlign: 'center',
                        border: '1px solid var(--border)',
                    }}
                >
                    <div
                        style={{
                            fontSize: '0.7rem',
                            fontFamily: 'var(--font-mono)',
                            color: 'var(--fg-muted)',
                            textTransform: 'uppercase',
                            letterSpacing: '0.08em',
                            marginBottom: 4,
                        }}
                    >
                        温度
                    </div>
                    <div
                        style={{
                            fontFamily: 'var(--font-display)',
                            fontWeight: 700,
                            fontSize: 'clamp(1.5rem, 3vw, 2rem)',
                            color: hasData ? 'var(--status-danger)' : 'var(--fg-muted)',
                            lineHeight: 1,
                            marginBottom: 2,
                        }}
                    >
                        {hasData ? temperature.toFixed(1) : '--'}
                        <span
                            style={{
                                fontSize: '0.75em',
                                fontWeight: 500,
                                color: 'var(--fg-secondary)',
                            }}
                        >
                            °C
                        </span>
                    </div>
                    <div
                        style={{
                            fontSize: '0.7rem',
                            color: 'var(--fg-muted)',
                        }}
                    >
                        {hasData ? '实际监测' : '等待数据'}
                    </div>
                </div>

                {/* 湿度 */}
                <div
                    style={{
                        background: 'var(--bg-elevated)',
                        borderRadius: 'var(--radius-md)',
                        padding: 'clamp(0.75rem, 1.5vw, 1rem)',
                        textAlign: 'center',
                        border: '1px solid var(--border)',
                    }}
                >
                    <div
                        style={{
                            fontSize: '0.7rem',
                            fontFamily: 'var(--font-mono)',
                            color: 'var(--fg-muted)',
                            textTransform: 'uppercase',
                            letterSpacing: '0.08em',
                            marginBottom: 4,
                        }}
                    >
                        湿度
                    </div>
                    <div
                        style={{
                            fontFamily: 'var(--font-display)',
                            fontWeight: 700,
                            fontSize: 'clamp(1.5rem, 3vw, 2rem)',
                            color: hasData ? 'var(--status-info)' : 'var(--fg-muted)',
                            lineHeight: 1,
                            marginBottom: 2,
                        }}
                    >
                        {hasData ? humidity.toFixed(1) : '--'}
                        <span
                            style={{
                                fontSize: '0.75em',
                                fontWeight: 500,
                                color: 'var(--fg-secondary)',
                            }}
                        >
                            %
                        </span>
                    </div>
                    <div
                        style={{
                            fontSize: '0.7rem',
                            color: 'var(--fg-muted)',
                        }}
                    >
                        {hasData ? '相对湿度' : '等待数据'}
                    </div>
                </div>
            </div>
        </div>
    );
}
