[Files]
Source: C:\Development\WestbergConsulting\Projects\Phasor\Release\Phasor.exe; DestDir: {app}
Source: nitrolm\nitrolm.dll; DestDir: {app}
Source: PhasorProfessional\UpdateClient\PhasorProfessionalUpdate.exe; DestDir: {app}
Source: help\Phasor.chm; DestDir: {app}
Source: parts.dat; DestDir: {app}
Source: parts_h.dat; DestDir: {app}
[Setup]
MinVersion=0,5.0.2195
AppCopyright=Westberg Consulting 1999-2012
AppName=Phasor Professional
AppVerName=Phasor Professional 2.1.1
LicenseFile=C:\Development\WestbergConsulting\Projects\Phasor\legal\license.txt
DefaultDirName={pf}\Westberg Consulting\Phasor Professional
ShowLanguageDialog=no
LanguageDetectionMethod=none
AppPublisher=Westberg Consulting
AppPublisherURL=http://www.westbergconsulting.com
AppVersion=2.1.1
AppID={{90DBB415-F870-4094-A5DE-C1DE941430EB}
UninstallDisplayIcon={app}\Phasor.exe
DefaultGroupName=Westberg Consulting\Phasor Professional
UsePreviousGroup=false
InternalCompressLevel=ultra
OutputDir=Installs
OutputBaseFilename=PhasorInstall_2.1.1
SolidCompression=true
VersionInfoVersion=2.1.1
VersionInfoCompany=Westberg Consulting
VersionInfoDescription=Phasor Professional Install
VersionInfoTextVersion=2.1.1
VersionInfoCopyright=Westberg Consulting 1999-2012
Compression=lzma/ultra
WizardImageFile=compiler:wizmodernimage-IS.bmp
WizardSmallImageFile=compiler:wizmodernsmallimage-IS.bmp
[Icons]
Name: {group}\Phasor Professional; Filename: {app}\Phasor.exe; WorkingDir: {app}; IconFilename: {app}\Phasor.exe; Comment: Launch Phasor Professional; IconIndex: 0
Name: {group}\Phasor Pro Help; Filename: {app}\Phasor.chm; WorkingDir: {app}; IconFilename: {app}\Phasor.chm; Comment: Launch Phasor Professional Help
[Registry]
Root: HKCU; Subkey: Software\Phasor21; ValueType: none; Flags: uninsdeletekey
Root: HKCR; Subkey: .phs; ValueType: string; ValueName: ; ValueData: PhasorProFile; Flags: uninsdeletevalue
Root: HKCR; Subkey: PhasorProFile; ValueType: string; ValueName: ; ValueData: Phasor Professional File; Flags: uninsdeletekey
Root: HKCR; Subkey: PhasorProFile\DefaultIcon; ValueType: string; ValueName: ; ValueData: {app}\Phasor.exe,1
Root: HKCR; Subkey: PhasorProFile\shell\open\command; ValueType: string; ValueName: ; ValueData: """{app}\Phasor.exe"" ""%1"""
[Run]
Filename: {app}\PhasorProfessionalUpdate.exe; Parameters: /PermissionManagerInstall; WorkingDir: {app}; Flags: runhidden
[UninstallRun]
Filename: {app}\PhasorProfessionalUpdate.exe; Parameters: /PermissionManagerUninstall; WorkingDir: {app}; Flags: runhidden
[UninstallDelete]
Name: {app}; Type: filesandordirs

