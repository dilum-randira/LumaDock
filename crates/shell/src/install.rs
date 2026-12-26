// Modified for LumaDock on 2026-12-26. See NOTICE.md.
//! Portable build. No registry, installer or Claude configuration changes.
use windows::core::{w, Error, HSTRING};
use windows::Win32::UI::WindowsAndMessaging::*;
pub fn autostart() -> bool { false }
pub fn set_autostart(_:bool) -> windows::core::Result<()> { Ok(()) }
pub fn refresh() {}
pub fn claude_ready() -> bool { false }
pub fn claude_setup() -> Result<(),String> { Err("AI integration disabled".into()) }
pub fn failed(e: &Error) {
    if std::env::var_os("LUMADOCK_TEST").is_some() {
        return eprintln!("{e}");
    }
    unsafe {
        MessageBoxW(None, &HSTRING::from(e.message()), w!("LumaDock"), MB_OK | MB_ICONERROR);
    }
}

