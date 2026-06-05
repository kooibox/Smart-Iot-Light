export function StatusCard({ icon, label, value, variant = 'neutral', pulse = false }) {
    const colorMap = {
        on: 'var(--status-on)',
        off: 'var(--status-off)',
        warn: 'var(--status-warn)',
        danger: 'var(--status-danger)',
        info: 'var(--status-info)',
        neutral: 'var(--fg-secondary)',
    };

    const accentColor = colorMap[variant] || colorMap.neutral;

    return (
        <div
            className="card-enter"
            style={{
                background: 'var(--bg-card)',
                border: '1px solid var(--border)',
                borderRadius: 'var(--radius-md)',
                padding: 'clamp(0.75rem, 2vw, 1.25rem)',
                display: 'flex',
                alignItems: 'center',
                gap: 'clamp(0.75rem, 1.5vw, 1rem)',
                transition: 'border-color 0.3s, box-shadow 0.3s',
                borderColor: pulse ? accentColor : 'var(--border)',
                boxShadow: pulse ? `0 0 16px ${accentColor}22` : 'none',
            }}
        >
            {/* Icon */}
            <div
                style={{
                    width: 40,
                    height: 40,
                    borderRadius: 'var(--radius-sm)',
                    background: `${accentColor}18`,
                    display: 'flex',
                    alignItems: 'center',
                    justifyContent: 'center',
                    fontSize: '1.25rem',
                    flexShrink: 0,
                    color: accentColor,
                    animation: pulse ? 'blink 1.5s ease-in-out infinite' : 'none',
                }}
                dangerouslySetInnerHTML={{ __html: icon }}
            />

            {/* Content */}
            <div style={{ minWidth: 0 }}>
                <div
                    style={{
                        fontSize: '0.75rem',
                        fontFamily: 'var(--font-mono)',
                        color: 'var(--fg-muted)',
                        textTransform: 'uppercase',
                        letterSpacing: '0.08em',
                        marginBottom: 2,
                    }}
                >
                    {label}
                </div>
                <div
                    style={{
                        fontSize: 'clamp(1rem, 2vw, 1.25rem)',
                        fontWeight: 600,
                        fontFamily: 'var(--font-display)',
                        color: pulse ? accentColor : 'var(--fg-primary)',
                        transition: 'color 0.3s',
                        overflow: 'hidden',
                        textOverflow: 'ellipsis',
                        whiteSpace: 'nowrap',
                    }}
                >
                    {value}
                </div>
            </div>
        </div>
    );
}
