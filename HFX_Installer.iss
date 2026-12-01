#define MyAppName "HFX - Hustle N Flow Effect"
#define MyAppVersion "1.0.1"
#define MyAppPublisher "Hustle N Flow"
#define MyAppURL "https://payhip.com/HFCommunity"
#define PluginSource "build\HFX_artefacts\Release\VST3\HFX.vst3"

[Setup]
AppId={{8F3B0A64-8A1B-4F9D-9D65-7C5F0D7A1B10}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppVerName={#MyAppName} {#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
VersionInfoCompany={#MyAppPublisher}
VersionInfoDescription=Windows 64-bit VST3 audio effect plug-in
VersionInfoProductName=HFX
VersionInfoProductVersion={#MyAppVersion}
DefaultDirName={commoncf}\VST3\HFX.vst3
DisableDirPage=yes
DisableProgramGroupPage=yes
PrivilegesRequired=admin
ArchitecturesInstallIn64BitMode=x64
ArchitecturesAllowed=x64
OutputDir=installer_output
OutputBaseFilename=HFX_Setup_{#MyAppVersion}_Windows_x64
Compression=lzma2/ultra64
SolidCompression=yes
WizardStyle=modern
Uninstallable=yes
CloseApplications=no
SetupLogging=yes
ShowLanguageDialog=no
UninstallDisplayName={#MyAppName}

[Messages]
WelcomeLabel1=Welcome to HFX Setup
WelcomeLabel2=This wizard will install HFX {#MyAppVersion}, the Windows 64-bit VST3 audio effect plug-in.%n%nClose your DAW before continuing. HFX will be installed to the standard system VST3 folder.
FinishedHeadingLabel=HFX installation complete
FinishedLabel=HFX has been installed.%n%nRestart your DAW and rescan VST3 plug-ins if it does not appear.

[Files]
Source: "{#PluginSource}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "README_FIRST.txt"; DestDir: "{app}\Documentation"; Flags: ignoreversion
Source: "GET_HFX_SETUP_EXE.txt"; DestDir: "{app}\Documentation"; Flags: ignoreversion

[Code]
procedure CurStepChanged(CurStep: TSetupStep);
begin
  if CurStep = ssPostInstall then
    MsgBox('HFX has been installed to:' + #13#10 +
      ExpandConstant('{app}') + #13#10 + #13#10 +
      'Supported format: Windows 64-bit VST3.' + #13#10 +
      'Restart your DAW and rescan VST3 plug-ins. In Ableton Live 11, open Preferences > Plug-Ins and click Rescan.',
      mbInformation, MB_OK);
end;
