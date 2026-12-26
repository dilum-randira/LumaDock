// LumaDock privacy regression tests, 2026-12-26.
use smooth_core::config::Config;

#[test]
fn sensitive_features_require_opt_in() {
    for c in [Config::default(), Config::parse("")] {
        let g = c.general;
        assert!(!g.replace_taskbar && !g.win_key && !g.alt_tab && !g.media_keys && !g.clips_key);
        assert!(!g.updates && !c.feeds.clipboard && !c.alerts.codes && !c.alerts.shots);
        assert!(!c.ai.codex && !c.ai.t3 && c.ai.sources.is_empty());
        assert!(c.feeds.github.is_empty() && c.feeds.calendars.is_empty() && c.weather.town.is_none());
    }
}
