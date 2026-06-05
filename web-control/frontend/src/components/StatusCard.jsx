const colorMap = {
    on: 'var(--status-on)',
    off: 'var(--status-off)',
    warn: 'var(--status-warn)',
    danger: 'var(--status-danger)',
    info: 'var(--status-info)',
    neutral: 'var(--fg-secondary)',
};

const labelMap = {
    on: '活跃',
    off: '待机',
    warn: '告警',
    danger: '异常',
    info: '正常',
};

export function StatusCard({ icon, label, value, variant = 'neutral', pulse = false }) {
    const accentColor = colorMap[variant] || colorMap.neutral;
    const statusLabel = labelMap[variant] || '';

    return (
        <div
            className="card-enter"
            style={{
                background: 'var(--bg-card)',
                border: `1px solid ${pulse ? accentColor : 'var(--border)'}`,
                borderRadius: 'var(--radius-md)',
                padding: 'clamp(0.75rem, 2vw, 1.25rem)',
                display: 'flex',
                flexDirection: 'column',
                gap: '0.5rem',
                transition: 'border-color 0.3s, box-shadow 0.3s, transform 0.2s',
                boxShadow: pulse
                    ? `0 0 0 3px ${accentColor}18, var(--shadow-sm)`
                    : 'var(--shadow-sm)',
                position: 'relative',
                overflow: 'hidden',
            }}
            onMouseEnter={(e) => {
                e.currentTarget.style.transform = 'translateY(-2px)';
                e.currentTarget.style.boxShadow = 'var(--shadow-md)';
            }}
            onMouseLeave={(e) => {
                e.currentTarget.style.transform = '';
                e.currentTarget.style.boxShadow = pulse
                    ? `0 0 0 3px ${accentColor}18, var(--shadow-sm)`
                    : 'var(--shadow-sm)';
            }}
        >
            {/* Top accent line */}
            <div
                style={{
                    position: 'absolute',
                    top: 0,
                    left: '1rem',
                    right: '1rem',
                    height: 2,
                    borderRadius: '0 0 2px 2px',
                    background: accentColor,
                    opacity: pulse ? 1 : 0.3,
                    transition: 'opacity 0.3s',
                }}
            />

            {/* Icon + status badge */}
            <div style={{ display: 'flex', alignItems: 'center', justifyContent: 'space-between' }}>
                <div
                    style={{
                        width: 36,
                        height: 36,
                        borderRadius: 'var(--radius-sm)',
                        background: `${accentColor}12`,
                        display: 'flex',
                        alignItems: 'center',
                        justifyContent: 'center',
                        fontSize: '1.1rem',
                        color: accentColor,
                        transition: 'background 0.3s',
                    }}
                    dangerouslySetInnerHTML={{ __html: icon }}
                />
                {statusLabel && (
                    <span
                        style={{
                            fontSize: '0.6rem',
                            fontFamily: 'var(--font-mono)',
                            color: accentColor,
                            background: `${accentColor}10`,
                            padding: '0.15rem 0.45rem',
                            borderRadius: 10,
                            fontWeight: 600,
                            letterSpacing: '0.04em',
                        }}
                    >
                        {statusLabel}
                    </span>
                )}
            </div>

            {/* Content */}
            <div>
                <div
                    style={{
                        fontSize: '0.7rem',
                        fontFamily: 'var(--font-mono)',
                        color: 'var(--fg-muted)',
                        textTransform: 'uppercase',
                        letterSpacing: '0.06em',
                        marginBottom: 1,
                    }}
                >
                    {label}
                </div>
                <div
                    style={{
                        fontSize: 'clamp(1rem, 2vw, 1.2rem)',
                        fontWeight: 700,
                        fontFamily: 'var(--font-display)',
                        color: pulse ? accentColor : 'var(--fg-primary)',
                        transition: 'color 0.3s',
                    }}
                >
                    {value}
                </div>
            </div>
        </div>
    );
}
