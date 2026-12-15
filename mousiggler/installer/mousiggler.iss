; Mousiggler - Copyright (C) 2026 Jean-Michel EZES - SPDX-License-Identifier: GPL-3.0-or-later
; Installeur de l'édition installée de Mousiggler (Inno Setup 6).
; Compilation : ISCC.exe /DAppVersion=X.Y.Z installer\mousiggler.iss
; Entrée : build\installed\Mousiggler.exe   Sortie : build\Mousiggler_Setup_vX.Y.Z.exe

#ifndef AppVersion
  #define AppVersion "0.0.0"
#endif
#define AppName "Mousiggler"
#define AppExe  "Mousiggler.exe"

[Setup]
AppId={{7E55F66B-CBFF-4214-874F-B7DA40E69EB7}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
AppPublisher=Jean-Michel EZES
AppPublisherURL=https://github.com/jihemezes/tools
AppSupportURL=https://github.com/jihemezes/tools/tree/main/mousiggler
VersionInfoVersion={#AppVersion}
; Installation pour l'utilisateur courant, sans droits administrateur :
; {autopf} devient %LOCALAPPDATA%\Programs.
PrivilegesRequired=lowest
DefaultDirName={autopf}\{#AppName}
DefaultGroupName={#AppName}
DisableProgramGroupPage=yes
UninstallDisplayIcon={app}\{#AppExe}
UninstallDisplayName={#AppName}
SetupIconFile=..\res\app.ico
LicenseFile=..\LICENSE
AppCopyright=Copyright (C) 2026 Jean-Michel EZES - GNU GPL v3
OutputDir=..\build
OutputBaseFilename=Mousiggler_Setup_v{#AppVersion}
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
ShowLanguageDialog=yes
LanguageDetectionMethod=uilanguage
; Mousiggler doit être fermé pour installer ou désinstaller.
AppMutex=Local\Mousiggler.SingleInstance
CloseApplications=yes

[Languages]
Name: "en"; MessagesFile: "compiler:Default.isl"
Name: "fr"; MessagesFile: "compiler:Languages\French.isl"
Name: "es"; MessagesFile: "compiler:Languages\Spanish.isl"
Name: "it"; MessagesFile: "compiler:Languages\Italian.isl"
Name: "de"; MessagesFile: "compiler:Languages\German.isl"

[CustomMessages]
en.StartupTask=Start Mousiggler with Windows
fr.StartupTask=Lancer Mousiggler au démarrage de Windows
es.StartupTask=Iniciar Mousiggler con Windows
it.StartupTask=Avvia Mousiggler all'avvio di Windows
de.StartupTask=Mousiggler mit Windows starten
en.OtherTasks=Other options:
fr.OtherTasks=Autres options :
es.OtherTasks=Otras opciones:
it.OtherTasks=Altre opzioni:
de.OtherTasks=Weitere Optionen:

[Tasks]
; Les deux cases sont décochées par défaut.
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked
Name: "startup"; Description: "{cm:StartupTask}"; GroupDescription: "{cm:OtherTasks}"; Flags: unchecked

[Files]
Source: "..\build\installed\{#AppExe}"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\README.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\CHANGELOG.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\LICENSE"; DestDir: "{app}"; DestName: "LICENSE.txt"; Flags: ignoreversion

[Icons]
Name: "{group}\{#AppName}"; Filename: "{app}\{#AppExe}"
Name: "{group}\{cm:UninstallProgram,{#AppName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\{#AppExe}"; Tasks: desktopicon

[Registry]
; Démarrage avec Windows (même valeur que la case de la fenêtre Configuration).
Root: HKCU; Subkey: "Software\Microsoft\Windows\CurrentVersion\Run"; ValueType: string; ValueName: "{#AppName}"; ValueData: """{app}\{#AppExe}"""; Tasks: startup; Flags: uninsdeletevalue

[INI]
; La langue choisie dans l'installeur devient celle de l'application.
Filename: "{userappdata}\Mousiggler\Mousiggler.ini"; Section: "Mousiggler"; Key: "Language"; String: "{language}"

[Run]
Filename: "{app}\{#AppExe}"; Description: "{cm:LaunchProgram,{#AppName}}"; Flags: nowait postinstall skipifsilent

[UninstallRun]
; Retire aussi le démarrage automatique s'il a été activé depuis la fenêtre Configuration.
Filename: "{sys}\reg.exe"; Parameters: "delete ""HKCU\Software\Microsoft\Windows\CurrentVersion\Run"" /v Mousiggler /f"; Flags: runhidden; RunOnceId: "RemoveRunKey"

[UninstallDelete]
Type: filesandordirs; Name: "{userappdata}\Mousiggler"
