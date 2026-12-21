#ifndef AppVersion
    #error AppVersion must be supplied by package.py
#endif
#ifndef PackageDir
    #error PackageDir must be supplied by package.py
#endif
#ifndef OutputDir
    #error OutputDir must be supplied by package.py
#endif
#ifndef AppArchitecture
    #error AppArchitecture must be supplied by package.py
#endif

[Setup]
AppId={{3B727261-99C5-4EB0-A097-31D370A53789}
AppName=EUI Qt Widgets Gallery
AppVersion={#AppVersion}
AppPublisher=EUI
DefaultDirName={localappdata}\Programs\EUI Qt Widgets Gallery
UninstallFilesDir={localappdata}\Programs\EUI Qt Widgets Gallery Uninstall
DefaultGroupName=EUI Qt Widgets Gallery
PrivilegesRequired=lowest
#if AppArchitecture == "x64"
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
#else
ArchitecturesAllowed=x86compatible
#endif
MinVersion=10.0
DisableProgramGroupPage=yes
AllowNoIcons=yes
OutputDir={#OutputDir}
OutputBaseFilename=EUI-QtWidgets-Gallery-{#AppVersion}-windows-{#AppArchitecture}-qt5-setup
SetupIconFile=..\assets\eui-icon.ico
UninstallDisplayIcon={app}\EUI-QtWidgets-Gallery.exe
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Languages]
Name: "chinesesimplified"; MessagesFile: "ChineseSimplified.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "{#PackageDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\EUI Qt Widgets Gallery"; Filename: "{app}\EUI-QtWidgets-Gallery.exe"; WorkingDir: "{app}"
Name: "{autodesktop}\EUI Qt Widgets Gallery"; Filename: "{app}\EUI-QtWidgets-Gallery.exe"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\EUI-QtWidgets-Gallery.exe"; Description: "{cm:LaunchProgram,EUI Qt Widgets Gallery}"; Flags: nowait postinstall skipifsilent
