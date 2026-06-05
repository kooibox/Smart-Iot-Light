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
                boxShadow: 'var(--shadow-sm)',
                flex: 1,
                minHeight: 0,
                display: 'flex',
                flexDirection: 'column',
            }}
        >
            {/* Header */}
            <div
                style={{
                    fontFamily: 'var(--font-display)',
                    fontWeight: 700,
                    fontSize: 'clamp(1rem, 2vw, 1.2rem)',
                    marginBottom: 'clamp(0.75rem, 1.5vw, 1rem)',
                    color: 'var(--fg-primary)',
                    display: 'flex',
                    alignItems: 'center',
                    gap: 8,
                }}
            >
                <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round" style={{ color: 'var(--accent)' }}>
                    <path d="M14.5 2H10v8.5a2.5 2.5 0 0 0 5 0V2Z" />
                    <path d="M8 15V2H4.5a2.5 2.5 0 0 0 0 5H8" />
                    <path d="M16 10.5V22" />
                    <path d="M10 13v4a2.5 2.5 0 0 0 5 0v-4" />
                </svg>
                环境数据
            </div>

            {/* Sensor readings */}
            <div
                style={{
                    display: 'grid',
                    gridTemplateColumns: '1fr 1fr',
                    gap: 'clamp(0.5rem, 1vw, 0.75rem)',
                    flex: 1,
                    minHeight: 0,
                }}
            >
                {/* Temperature */}
                <div
                    style={{
                        background: 'var(--bg-elevated)',
                        borderRadius: 'var(--radius-md)',
                        padding: 'clamp(0.75rem, 1.5vw, 1rem)',
                        textAlign: 'center',
                        border: '1px solid var(--border)',
                        position: 'relative',
                        overflow: 'hidden',
                    }}
                >
                    <div
                        style={{
                            position: 'absolute',
                            top: 0,
                            left: 0,
                            right: 0,
                            height: 2,
                            background: 'var(--status-danger)',
                            opacity: hasData ? 0.5 : 0.1,
                        }}
                    />
                    <div
                        style={{
                            fontSize: '0.65rem',
                            fontFamily: 'var(--font-mono)',
                            color: 'var(--fg-muted)',
                            textTransform: 'uppercase',
                            letterSpacing: '0.06em',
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
                                fontSize: '0.65em',
                                fontWeight: 500,
                                color: 'var(--fg-secondary)',
                                marginLeft: 1,
                            }}
                        >
                            °C
                        </span>
                    </div>
                    <div
                        style={{
                            fontSize: '0.65rem',
                            color: 'var(--fg-muted)',
                        }}
                    >
                        {hasData ? '实际监测' : '等待数据'}
                    </div>
                </div>

                {/* Humidity */}
                <div
                    style={{
                        background: 'var(--bg-elevated)',
                        borderRadius: 'var(--radius-md)',
                        padding: 'clamp(0.75rem, 1.5vw, 1rem)',
                        textAlign: 'center',
                        border: '1px solid var(--border)',
                        position: 'relative',
                        overflow: 'hidden',
                    }}
                >
                    <div
                        style={{
                            position: 'absolute',
                            top: 0,
                            left: 0,
                            right: 0,
                            height: 2,
                            background: 'var(--status-info)',
                            opacity: hasData ? 0.5 : 0.1,
                        }}
                    />
                    <div
                        style={{
                            fontSize: '0.65rem',
                            fontFamily: 'var(--font-mono)',
                            color: 'var(--fg-muted)',
                            textTransform: 'uppercase',
                            letterSpacing: '0.06em',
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
                                fontSize: '0.65em',
                                fontWeight: 500,
                                color: 'var(--fg-secondary)',
                                marginLeft: 1,
                            }}
                        >
                            %
                        </span>
                    </div>
                    <div
                        style={{
                            fontSize: '0.65rem',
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
