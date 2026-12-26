// Modified for LumaDock on 2026-12-26. See NOTICE.md.
use windows::core::{w, Error, HSTRING};
use windows::Win32::UI::WindowsAndMessaging::*;
use smooth_platform::util;
use smooth_core::APP;
use windows::Win32::Foundation::E_FAIL;
use windows::Win32::System::Registry::HKEY_CURRENT_USER;

const RUN: &str = r"Software\Microsoft\Windows\CurrentVersion\Run";

fn command(path: &std::path::Path) -> windows::core::Result<String> {
    let path = path.to_str().ok_or_else(|| Error::new(E_FAIL, "Unsupported startup path"))?;
    let value = format!("\"{path}\"");
    if value.encode_utf16().count() > 260 {
        return Err(Error::new(E_FAIL, "Move LumaDock to a shorter path before enabling startup."));
    }
    Ok(value)
}

fn current_command() -> windows::core::Result<String> {
    let path = std::env::current_exe().map_err(|e| Error::new(E_FAIL, e.to_string()))?;
    command(&path)
}

pub fn autostart() -> bool {
    current_command().is_ok_and(|cmd| util::reg_text(HKEY_CURRENT_USER, RUN, APP).as_deref() == Some(cmd.as_str()))
}

pub fn set_autostart(on: bool) -> windows::core::Result<()> {
    if on {
        util::reg_set_text(HKEY_CURRENT_USER, RUN, APP, &current_command()?)?;
    } else if autostart() {
        util::reg_delete(HKEY_CURRENT_USER, RUN, APP);
    }
    if autostart() != on {
        return Err(Error::new(E_FAIL, "Could not change the Windows startup entry."));
    }
    Ok(())
}

#[test]
fn startup_paths() {
    use std::path::Path;
    assert_eq!(command(Path::new(r"C:\My Apps\LumaDock.exe")).unwrap(), "\"C:\\My Apps\\LumaDock.exe\"");
    assert!(command(Path::new(&"x".repeat(259))).is_err());
}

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

