; Flood Tuber Mod ES — Inno Setup Installer Script (OBS Studio 33+ ProgramData layout)
#define MyAppName "Flood Tuber Mod ES"
#ifndef MyAppVersion
  #define MyAppVersion "1.3.1"
#endif
#define MyAppPublisher "twistedwolfyt00 (original by justflood)"
#define MyAppURL "https://github.com"
#ifndef RepoRoot
  #define RepoRoot "..\.."
#endif
#ifndef SourceStageDir
  #define SourceStageDir "..\..\release\RelWithDebInfo\flood-tuber-mod-es"
#endif

[Setup]
AppId={{A3590500-2475-4C3D-9477-802F3F82D368}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultDirName={commonappdata}\obs-studio\plugins\flood-tuber-mod-es
UsePreviousAppDir=no
DisableDirPage=yes
DirExistsWarning=no
DefaultGroupName={#MyAppName}
DisableProgramGroupPage=yes
UninstallDisplayIcon={app}\icon.ico
PrivilegesRequired=admin
OutputBaseFilename=FloodTuber-Mod-ES-Installer-{#MyAppVersion}
Compression=lzma
SolidCompression=yes
WizardStyle=modern
SetupIconFile={#RepoRoot}\docs\release\icon.ico
LicenseFile={#RepoRoot}\LICENSE

[Languages]
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "turkish"; MessagesFile: "compiler:Languages\Turkish.isl"

[CustomMessages]
; --- Spanish ---
spanish.info_title=Acerca de Flood Tuber Mod ES
spanish.info_subtitle=Plugin gratuito y de código abierto para avatares PNGTuber en OBS Studio (OBS 33+)
spanish.info_body=Flood Tuber Mod ES  v{#MyAppVersion}%npor twistedwolfyt00 (original de justflood)%n%nhttps://github.com━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━%n%nTu avatar reacciona a tu micrófono. Cuando hablas se anima,%ny cuando estás en silencio vuelve a reposo o ejecuta acciones aleatorias.%n%nCARACTERÍSTICAS%n  ·  Animación al hablar con hasta 3 fotogramas de boca  (A → B → C)%n  ·  Parpadeo automático con intervalos aleatorios%n  ·  Hasta 10 cupos dinámicos de acción en reposo (GIF, WebP, APNG y secuencias)%n  ·  Movimiento al hablar y en reposo: Rebote, Temblor u Oscilación%n  ·  Biblioteca de avatares integrada y soporte de atajos (Hotkeys)%n  ·  Interfaz completa en Español, Inglés, Turco, Francés, Japonés y Chino%n%n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━%n%nREQUISITO:  Debe estar instalado OBS Studio 33.0 o superior.%n%nDespués de instalar:%n  Abre OBS Studio → Agregar fuente → "Avatar Flood Tuber"

; --- English ---
english.info_title=About Flood Tuber Mod ES
english.info_subtitle=A free, open-source PNGTuber avatar plugin for OBS Studio (OBS 33+)
english.info_body=Flood Tuber Mod ES  v{#MyAppVersion}%nby twistedwolfyt00 (original by justflood)%n%nhttps://github.com━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━%n%nYour avatar reacts to your microphone. When you speak it animates,%nwhen you go silent it returns to idle or triggers random idle actions.%n%nFEATURES%n  ·  Talking animation with up to 3 mouth frames  (A → B → C)%n  ·  Blink animation with randomized intervals%n  ·  Up to 10 dynamic idle action slots (GIF, WebP, APNG & numbered sequences)%n  ·  Talking & Idle motion effects:  Bounce, Shake, or Oscillating%n  ·  Built-in Avatar Library and OBS Hotkey slots%n  ·  Full Spanish, English, Turkish, French, Japanese, and Chinese localization%n%n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━%n%nREQUIREMENT:  OBS Studio 33.0 or newer must be installed.%n%nAfter installation:%n  Open OBS Studio → Add Source → "Flood Tuber Avatar"

; --- Turkish ---
turkish.info_title=Flood Tuber Mod ES Hakkında
turkish.info_subtitle=OBS Studio için ücretsiz, açık kaynaklı bir PNGTuber avatar eklentisi (OBS 33+)
turkish.info_body=Flood Tuber Mod ES  v{#MyAppVersion}%ntwistedwolfyt00 (orijinal: justflood)%n%nhttps://github.com━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━%n%nAvatarınız mikrofonunuza tepki verir. Konuştuğunuzda animasyon yapar,%nsessiz kaldığınızda boşta durumuna döner.%n%nÖZELLİKLER%n  ·  3 adede kadar ağız karesi ile konuşma animasyonu  (A → B → C)%n  ·  Rastgele aralıklı göz kırpma animasyonu%n  ·  10 adede kadar dinamik boşta aksiyon yuvası (GIF, WebP, APNG ve diziler)%n  ·  Konuşma ve boşta hareket efektleri:  Zıplama, Titreme veya Salınım%n  ·  Dahili Avatar Kütüphanesi ve kısayol desteği%n  ·  Tam İspanyolca, İngilizce, Türkçe, Fransızca, Japonca ve Çince dil desteği%n%n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━%n%nGEREKSİNİM:  OBS Studio 33.0 veya üzeri kurulu olmalıdır.%n%nKurulum sonrası:%n  OBS Studio'yu açın → Kaynak Ekle → "Flood Tuber Avatar"

[InstallDelete]
; Clean up legacy bin/64bit subfolder if present in ProgramData
Type: filesandordirs; Name: "{app}\bin"
; Clean up previous flood-tuber folder in ProgramData to avoid duplicate plugins
Type: filesandordirs; Name: "{commonappdata}\obs-studio\plugins\flood-tuber"
; Clean up legacy v1.1.0 binary files from OBS Studio Program Files folder
Type: files; Name: "{code:GetOBSDir}\obs-plugins\64bit\flood-tuber.dll"
Type: files; Name: "{code:GetOBSDir}\obs-plugins\64bit\flood-tuber.pdb"

[Files]
; Plugin DLL and data folder installed into C:\ProgramData\obs-studio\plugins\flood-tuber-mod-es
Source: "{#SourceStageDir}\flood-tuber-mod-es.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#SourceStageDir}\data\*"; DestDir: "{app}\data"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#RepoRoot}\docs\release\icon.ico"; DestDir: "{app}"; Flags: ignoreversion

[Code]
var
  InfoPage: TOutputMsgMemoWizardPage;

procedure InitializeWizard;
begin
  InfoPage := CreateOutputMsgMemoPage(
    wpWelcome,
    CustomMessage('info_title'),
    CustomMessage('info_subtitle'),
    '',
    CustomMessage('info_body')
  );
end;

function GetOBSDir(Param: String): String;
var
  InstallPath: String;
begin
  if RegQueryStringValue(HKLM64, 'SOFTWARE\OBS Studio', '', InstallPath) then
    Result := InstallPath
  else if RegQueryStringValue(HKLM32, 'SOFTWARE\OBS Studio', '', InstallPath) then
    Result := InstallPath
  else
    Result := ExpandConstant('{commonpf64}\obs-studio');
end;

function CopyDirRecursive(const SrcDir, DestDir: String): Boolean;
var
  FindRec: TFindRec;
  SrcFilePath, DestFilePath: String;
begin
  Result := True;
  if not ForceDirectories(DestDir) then
  begin
    Log('Failed to create directory: ' + DestDir);
    Result := False;
    Exit;
  end;

  if FindFirst(SrcDir + '\*', FindRec) then
  begin
    try
      repeat
        if (FindRec.Name <> '.') and (FindRec.Name <> '..') then
        begin
          SrcFilePath := SrcDir + '\' + FindRec.Name;
          DestFilePath := DestDir + '\' + FindRec.Name;
          if (FindRec.Attributes and FILE_ATTRIBUTE_DIRECTORY) <> 0 then
          begin
            if not CopyDirRecursive(SrcFilePath, DestFilePath) then
              Result := False;
          end
          else
          begin
            if not CopyFile(SrcFilePath, DestFilePath, False) then
            begin
              Log('Failed to copy file: ' + SrcFilePath + ' -> ' + DestFilePath);
              Result := False;
            end;
          end;
        end;
      until not FindNext(FindRec);
    finally
      FindClose(FindRec);
    end;
  end;
end;

procedure MigrateAndCleanLegacyData;
var
  LegacyDataDir, LegacyAvatarsDir, NewAvatarsDir, BackupAvatarsDir: String;
  BackupOk, MigrateOk: Boolean;
begin
  LegacyDataDir := GetOBSDir('') + '\data\obs-plugins\flood-tuber';
  if not DirExists(LegacyDataDir) then
    Exit;

  LegacyAvatarsDir := LegacyDataDir + '\avatars';
  if DirExists(LegacyAvatarsDir) then
  begin
    BackupAvatarsDir := ExpandConstant('{app}\backup_legacy_avatars');
    NewAvatarsDir := ExpandConstant('{app}\data\avatars');

    Log('Migrating legacy avatars from: ' + LegacyAvatarsDir);
    BackupOk := CopyDirRecursive(LegacyAvatarsDir, BackupAvatarsDir);
    MigrateOk := CopyDirRecursive(LegacyAvatarsDir, NewAvatarsDir);

    if BackupOk and MigrateOk then
    begin
      Log('Legacy avatars successfully backed up and migrated. Cleaning up: ' + LegacyDataDir);
      DelTree(LegacyDataDir, True, True, True);
    end
    else
    begin
      Log('Warning: Legacy avatar migration encountered an error; keeping legacy avatars folder safe.');
      DelTree(LegacyDataDir + '\locale', True, True, True);
    end;
  end
  else
  begin
    DelTree(LegacyDataDir, True, True, True);
  end;
end;

procedure CurStepChanged(CurStep: TSetupStep);
begin
  if CurStep = ssInstall then
  begin
    MigrateAndCleanLegacyData;
  end;
end;
