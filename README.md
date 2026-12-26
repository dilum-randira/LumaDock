# LumaDock

An independent, portable Windows 11 desktop companion written in C with native Win32 APIs.

## Current features

- Rounded floating dock with open-window buttons
- App launcher and window list
- Local clock and battery percentage
- Quick links to Windows settings

The dock keeps the original Windows taskbar visible. It requires no installation or administrator access. There are no global keyboard hooks, clipboard monitoring, automatic updates or automatic startup. The launcher opens the browser only when requested. Settings links use native Windows pages. The preview does not implement every feature of a full replacement shell.

## Download and run

Find the executable or ZIP in GitHub Releases. Scan the executable using Microsoft Defender before opening it. The preview is unsigned and has not been runtime-tested on Windows. Do not bypass antivirus warnings. Right-click the dock and choose **Exit LumaDock** to close it. To remove it, delete the portable executable.

## Build

From Linux with Bash, curl, Python 3, file and standard GNU tools:

```sh
bash scripts/build.sh
```

The script downloads a pinned LLVM-MinGW toolchain and checks its SHA-256, or uses an existing toolchain provided through the absolute path in LLVM_MINGW_DIR. It creates the Windows x64 binary, ZIP and checksum in dist/.

## Release process

GitHub Actions builds main and pull requests. After a successful build on main, the workflow publishes a prerelease for the version in VERSION if that release does not already exist. For each new release, increment VERSION, update the version resource and release notes, then push the changes to main. Existing published versions are not overwritten.

The source is independently authored. No Smooth code is included.
