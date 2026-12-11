; Inno Setup script for the VoiceEngine Windows VST3 installer.
; Build with:
;   ISCC /DAppVersion=<x.y.z> /DSourceDir=<dir containing VoiceEngine.vst3> /DRepoDir=<repo root> /O<outdir> installer\VoiceEngine.iss

#ifndef AppVersion
  #error AppVersion must be defined
#endif
#ifndef SourceDir
  #error SourceDir must be defined
#endif
#ifndef RepoDir
  #error RepoDir must be defined
#endif

[Setup]
AppId={{2B030EFF-C534-408A-B580-7B624A65FBEC}
AppName=VoiceEngine
AppVersion={#AppVersion}
AppVerName=VoiceEngine {#AppVersion}
AppPublisher=Latticeworks1
AppPublisherURL=https://github.com/Latticeworks1/VoiceEngine
AppSupportURL=https://github.com/Latticeworks1/VoiceEngine/issues
; The plugin goes into the shared VST3 folder; {app} only holds the uninstaller.
DefaultDirName={autopf}\VoiceEngine
DisableDirPage=yes
DisableProgramGroupPage=yes
UninstallFilesDir={app}
UninstallDisplayName=VoiceEngine {#AppVersion} (VST3)
LicenseFile={#RepoDir}\LICENSE
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputBaseFilename=VoiceEngine-windows-setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
CloseApplications=no

[Files]
Source: "{#SourceDir}\VoiceEngine.vst3\*"; DestDir: "{commoncf64}\VST3\VoiceEngine.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\VoiceEngine.vst3"

[Messages]
FinishedLabel=VoiceEngine has been installed to the shared VST3 folder. Rescan plugins in your DAW to find it.
