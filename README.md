# LumaDock 0.4.0

A customizable glass dock for Windows 11 x64. Choose **one** edition.

| Download | Size | Which should I choose? |
| --- | ---: | --- |
| **[Download Setup (.exe)](https://github.com/dilum-randira/LumaDock/releases/download/v0.4.0/LumaDock-Setup.exe)** | 3.06 MB | Recommended for everyday use. Installs for your account with a Start menu shortcut and a standard uninstaller. |
| **[Download Portable (.exe)](https://github.com/dilum-randira/LumaDock/releases/download/v0.4.0/LumaDock-Portable.exe)** | 3.34 MB | Run directly from a folder you choose. No installation needed. |

Both editions support optional **Start with Windows**. Quit any running copy before switching or updating.

This preview is unsigned. Verify the [SHA-256 checksums](https://github.com/dilum-randira/LumaDock/releases/download/v0.4.0/SHA256SUMS.txt) with `Get-FileHash` and scan locally. Keep antivirus protection enabled and stop if flagged.

[Release notes](https://github.com/dilum-randira/LumaDock/releases/tag/v0.4.0) · [License](LICENSE) · [Project notices](NOTICE.md)

<img width="1672" height="941" alt="LumaDock_ Make Windows Yours" src="https://github.com/user-attachments/assets/c4b53750-50d6-4027-a7e9-bf71b3bbffc4" />

<img width="960" height="480" alt="lumadock-ad-demo" src="https://github.com/user-attachments/assets/b147f629-14dd-4848-b6d0-33386b674c5b" />

## Getting started

- **LumaDock-Setup.exe** installs for your Windows account with a Start menu shortcut. Desktop shortcut and sign-in launch are optional. Quit before removing it through Windows Installed apps.
- **LumaDock-Portable.exe** runs from a folder you choose. Disable startup before moving or deleting it. Use the portable filename for the commands below.

In **Settings → General**, enable **Start with Windows** to launch at sign-in. This is off on a fresh setup. Both editions share settings and one per-user startup entry. Enabling one replaces the other. Upgrades preserve existing registration. Windows Startup Apps can disable launch independently. Turn on **Replace the taskbar** separately if desired.

Run `LumaDock.exe --try` alongside Windows without replacing the taskbar or taking over keyboard shortcuts. Normal launch also defaults to keeping the Windows taskbar and shortcuts. Quit through Settings → About → Quit or run `LumaDock.exe --quit`. If needed, use `LumaDock.exe --restore` to bring the Windows taskbar back.

## Privacy

No automatic updates, Claude integration or reading of Codex or T3 session files. Clipboard history, screenshot offers and login-code suggestions start off. Enabling history can store sensitive copied material. Settings, notes, activity and caches can remain in %LOCALAPPDATA%\LumaDock after exit or uninstall. Back up anything you need before clearing this folder. Windows notifications, media, window titles and app usage can be processed locally. Weather uses Open-Meteo when configured. Calendar feeds and GitHub contributions use the addresses or username you supply. Browser searches open externally. A helper process supports taskbar recovery in normal mode.

## Build and verification

Use Windows x64 with stable Rust (MSVC), Visual Studio C++ build tools and the Windows SDK. From the repository root, run the **Restore project icon** PowerShell command in the [Windows build workflow](.github/workflows/release.yml). Then run

```powershell
cargo test --workspace --locked
cargo build --release --locked --bin LumaDock
```

Output is target/release/LumaDock.exe. CI tests the workspace and version command on Windows, checks the packaged binary with ClamAV, and publishes a prerelease only after success. These checks cannot guarantee safety or full interactive compatibility. To publish a new version, update Cargo.toml, Cargo.lock and RELEASE_NOTES.md together.
