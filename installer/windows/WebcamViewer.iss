; Inno Setup script for CAM by COTERIA (Windows)
; Build: iscc installer\windows\WebcamViewer.iss  (run from the repository root after the CMake build)
; Файл сохранён в UTF-8 с BOM: так Inno Setup 6 правильно читает кириллицу в [CustomMessages].

#define MyAppName "CAM"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "COTERIA"
#define ArtefactsDir "..\..\build\WebcamVST_artefacts\Release"

[Setup]
; Новый идентификатор: CAM считается новым продуктом (прежний "Webcam Viewer" остаётся отдельным)
AppId={{D3A6F1B2-8C47-4E9A-B5D0-6F2E1C7A9B38}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
DisableProgramGroupPage=yes
PrivilegesRequired=admin
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
OutputDir=..\..\installer_out
OutputBaseFilename=CAM-Setup-Windows
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
UninstallDisplayName={#MyAppName}
; В начале установки спрашивается язык (English / Русский)
ShowLanguageDialog=yes
; Логотип: иконка установщика и картинки мастера (пути относительно этого файла)
SetupIconFile=WebcamViewer.ico
WizardImageFile=wizard-164.bmp,wizard-328.bmp
WizardSmallImageFile=wizard-small-55.bmp,wizard-small-110.bmp

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "russian"; MessagesFile: "compiler:Languages\Russian.isl"

[CustomMessages]
english.TypeFull=Full installation (VST3 plugin + standalone app)
russian.TypeFull=Полная установка (плагин VST3 + отдельное приложение)
english.TypePlugin=VST3 plugin only
russian.TypePlugin=Только плагин VST3
english.TypeCustom=Custom installation
russian.TypeCustom=Выборочная установка
english.CompVst3=VST3 plugin (C:\Program Files\Common Files\VST3)
russian.CompVst3=Плагин VST3 (C:\Program Files\Common Files\VST3)
english.CompStandalone=Standalone app (for testing the camera without a DAW)
russian.CompStandalone=Отдельное приложение (проверка камеры без DAW)
english.RunStandalone=Launch CAM (standalone)
russian.RunStandalone=Запустить CAM (отдельное приложение)

[Types]
Name: "full"; Description: "{cm:TypeFull}"
Name: "plugin"; Description: "{cm:TypePlugin}"
Name: "custom"; Description: "{cm:TypeCustom}"; Flags: iscustom

[Components]
Name: "vst3"; Description: "{cm:CompVst3}"; Types: full plugin custom; Flags: fixed
Name: "standalone"; Description: "{cm:CompStandalone}"; Types: full

[InstallDelete]
; Сначала стираем папку плагина целиком, чтобы после обновления в ней не остались старые файлы
Type: filesandordirs; Name: "{commoncf64}\VST3\CAM.vst3"
; Прежнее имя плагина, чтобы в DAW не было двух копий
Type: filesandordirs; Name: "{commoncf64}\VST3\Webcam Viewer.vst3"

[Files]
Source: "{#ArtefactsDir}\VST3\CAM.vst3\*"; DestDir: "{commoncf64}\VST3\CAM.vst3"; Components: vst3; Flags: recursesubdirs createallsubdirs ignoreversion
Source: "{#ArtefactsDir}\Standalone\CAM.exe"; DestDir: "{app}"; Components: standalone; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\{#MyAppName}"; Filename: "{app}\CAM.exe"; Components: standalone

[Run]
Filename: "{app}\CAM.exe"; Description: "{cm:RunStandalone}"; Flags: nowait postinstall skipifsilent unchecked; Components: standalone
