#define MyAppName "HFX - Hustle N Flow Effect"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "HF Community"
#define MyAppURL "https://payhip.com/HFCommunity"
#define PluginSource "build\HFX_artefacts\Release\VST3\HFX.vst3"

[Setup]
AppId={{8F3B0A64-8A1B-4F9D-9D65-7C5F0D7A1B10}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
DefaultDirName={commoncf}\VST3\HFX.vst3
DisableDirPage=no
DirExistsWarning=no
UsePreviousAppDir=yes
DisableProgramGroupPage=yes
PrivilegesRequired=admin
ArchitecturesInstallIn64BitMode=x64
ArchitecturesAllowed=x64
OutputDir=installer_output
OutputBaseFilename=HFX_Setup_1.0.0_x64
Compression=lzma2/ultra64
SolidCompression=yes
WizardStyle=modern
VersionInfoVersion=1.0.0.0
VersionInfoTextVersion=1.0.0
VersionInfoCompany=HF Community
VersionInfoDescription=HFX Setup Installer
VersionInfoProductName=HFX - Hustle N Flow Effect
VersionInfoProductVersion=1.0.0
VersionInfoCopyright=Copyright (C) 2026 HF Community
WizardImageFile=InstallerAssets\HFX_Wizard.bmp
WizardSmallImageFile=InstallerAssets\HFX_WizardSmall.bmp
Uninstallable=yes
CloseApplications=yes
CloseApplicationsFilter=*.exe
LicenseFile=HFX_TERMS.txt
AppComments=Windows 64-bit VST3 audio effect plug-in for supported DAWs.
AppSupportURL=https://payhip.com/HFCommunity

[Files]
Source: "{#PluginSource}\\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Code]
procedure CurStepChanged(CurStep: TSetupStep);
var
  DefaultVST3Path: String;
  InstalledPath: String;
begin
  if CurStep = ssPostInstall then
  begin
    DefaultVST3Path := ExpandConstant('{commoncf}\VST3\HFX.vst3');
    InstalledPath := ExpandConstant('{app}');
    if CompareText(InstalledPath, DefaultVST3Path) = 0 then
      MsgBox('HFX has been installed to the system VST3 folder.' + #13#10 +
        'Restart your DAW and rescan VST3 plug-ins.', mbInformation, MB_OK)
    else
      MsgBox('HFX has been installed to:' + #13#10 + InstalledPath + #13#10 +
        'Restart your DAW and rescan VST3 plug-ins. If needed, add this folder to your DAW''s VST3 scan locations.',
        mbInformation, MB_OK);
  end;
end;
