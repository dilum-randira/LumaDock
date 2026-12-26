<img width="1672" height="941" alt="LumaDock_ Make Windows Yours" src="https://github.com/user-attachments/assets/c4b53750-50d6-4027-a7e9-bf71b3bbffc4" />

<img width="960" height="480" alt="lumadock-ad-demo" src="https://github.com/user-attachments/assets/b147f629-14dd-4848-b6d0-33386b674c5b" />



# LumaDock 0.2.0

A portable Windows 11 x64 desktop shell derived from [Smooth](https://github.com/fursonek/smooth). See [attribution and changes](NOTICE.md) and [GPLv3](LICENSE). The earlier C prototype remains in the v0.1.0 tag.

## Try it

Download the preview from [Releases](https://github.com/dilum-randira/LumaDock/releases). Verify SHA256SUMS.txt with Get-FileHash and scan locally. This unsigned preview may trigger antivirus warnings. Leave protections enabled and stop if flagged.

Run `LumaDock.exe --try` alongside Windows without replacing the taskbar or taking over keyboard shortcuts. Normal launch also defaults to keeping the Windows taskbar and shortcuts. Customize the glass, tint, theme, bar layout, panels, media and Start menu in Settings. Quit through Settings → About → Quit or run `LumaDock.exe --quit`. If needed, use `LumaDock.exe --restore` to bring the Windows taskbar back.

## Privacy

No installation, startup entry, self-update, Claude integration or reading of Codex or T3 session files. Clipboard history, screenshot offers and login-code suggestions start off. Enabling history can store sensitive copied material. Settings, notes, activity and caches can remain in %LOCALAPPDATA%\LumaDock after exit. Back up anything you need before clearing this folder. Windows notifications, media, window titles and app usage can be processed locally. Weather uses Open-Meteo when configured. Calendar feeds and GitHub contributions use the addresses or username you supply. Browser searches open externally. A helper process supports taskbar recovery in normal mode.

## Build and verification

Use a Windows x64 machine with stable Rust (MSVC), Visual Studio C++ build tools and Windows SDK. In PowerShell run

```powershell
[IO.File]::WriteAllBytes("$PWD/crates/shell/res/smooth.ico",[Convert]::FromBase64String((Get-Content icon.ico.base64 -Raw)))
cargo test --workspace --locked
cargo build --release --locked -p smooth-shell
```

Output is target/release/LumaDock.exe. CI tests the workspace and version command on Windows, checks the packaged binary with ClamAV, and publishes a prerelease only after success. These checks cannot guarantee safety or full interactive compatibility. To publish a new version, update Cargo.toml, Cargo.lock and RELEASE_NOTES.md together.
