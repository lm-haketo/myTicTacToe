; Inno Setup 6 script for Co Caro (Gomoku 12x12)
; Build via: iscc installer\co_caro.iss

#define MyAppName "Co Caro"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "Co Caro Contributors"
#define MyAppExeName "co_caro.exe"

[Setup]
AppId={{9BB62CAA-B137-49E9-8BD4-D1327A50E25D}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={localappdata}\Programs\CoCaro
DefaultGroupName={#MyAppName}
PrivilegesRequired=lowest
OutputDir=.
OutputBaseFilename=CoCaro_Setup_Inno
SetupIconFile=..\co_caro\resources\logo.ico
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"

[Files]
Source: "..\x64\Release\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; WorkingDir: "{app}"
Name: "{group}\{cm:UninstallProgram,{#MyAppName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent
