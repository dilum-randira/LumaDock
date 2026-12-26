[Setup]
AppId=LumaDock
AppName=LumaDock
AppVersion={#DockVersion}
DefaultDirName={localappdata}\Programs\LumaDock
DisableDirPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir=dist
OutputBaseFilename=LumaDock-Setup
SetupIconFile=crates\shell\res\smooth.ico
UninstallDisplayIcon={app}\LumaDock.exe
UsePreviousTasks=no
RestartApplications=no
[Tasks]
Name: "desktop"; Description: "Create a desktop shortcut"; Flags: unchecked
Name: "startup"; Description: "Start LumaDock when I sign in"; Flags: unchecked
[Files]
Source: "dist\LumaDock-Portable.exe"; DestDir: "{app}"; DestName: "LumaDock.exe"; Flags: ignoreversion
Source: "LICENSE"; DestDir: "{app}"
Source: "NOTICE.md"; DestDir: "{app}"
[Icons]
Name: "{userprograms}\LumaDock"; Filename: "{app}\LumaDock.exe"
Name: "{userdesktop}\LumaDock"; Filename: "{app}\LumaDock.exe"; Tasks: desktop
[Registry]
Root: HKCU; Subkey: "Software\Microsoft\Windows\CurrentVersion\Run"; ValueType: string; ValueName: "LumaDock"; ValueData: """{app}\LumaDock.exe"""; Tasks: startup
[Run]
Filename: "{app}\LumaDock.exe"; Description: "Launch LumaDock"; Flags: postinstall nowait skipifsilent unchecked
[Code]
procedure CurUninstallStepChanged(Step: TUninstallStep);
var
  Key, Value: String;
begin
  if Step = usUninstall then begin
    Key := 'Software\Microsoft\Windows\CurrentVersion\Run';
    if RegQueryStringValue(HKCU, Key, 'LumaDock', Value) then
      if CompareText(Value, ExpandConstant('"{app}\LumaDock.exe"')) = 0 then
        RegDeleteValue(HKCU, Key, 'LumaDock');
  end;
end;
