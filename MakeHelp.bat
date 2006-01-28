@echo off
REM -- First make map file from Microsoft Visual C++ generated resource.h
echo // MAKEHELP.BAT generated Help Map file.  Used by PHASOR.HPJ. >"hlp\Phasor.hm"
echo. >>"hlp\Phasor.hm"
echo // Commands (ID_* and IDM_*) >>"hlp\Phasor.hm"
makehm ID_,HID_,0x10000 IDM_,HIDM_,0x10000 resource.h >>"hlp\Phasor.hm"
echo. >>"hlp\Phasor.hm"
echo // Prompts (IDP_*) >>"hlp\Phasor.hm"
makehm IDP_,HIDP_,0x30000 resource.h >>"hlp\Phasor.hm"
echo. >>"hlp\Phasor.hm"
echo // Resources (IDR_*) >>"hlp\Phasor.hm"
makehm IDR_,HIDR_,0x20000 resource.h >>"hlp\Phasor.hm"
echo. >>"hlp\Phasor.hm"
echo // Dialogs (IDD_*) >>"hlp\Phasor.hm"
makehm IDD_,HIDD_,0x20000 resource.h >>"hlp\Phasor.hm"
echo. >>"hlp\Phasor.hm"
echo // Frame Controls (IDW_*) >>"hlp\Phasor.hm"
makehm IDW_,HIDW_,0x50000 resource.h >>"hlp\Phasor.hm"
REM -- Make help for Project PHASOR


echo Building Win32 Help files
start /wait hcw /C /E /M "hlp\Phasor.hpj"
if errorlevel 1 goto :Error
if not exist "hlp\Phasor.hlp" goto :Error
if not exist "hlp\Phasor.cnt" goto :Error
echo.
if exist Debug\nul copy "hlp\Phasor.hlp" Debug
if exist Debug\nul copy "hlp\Phasor.cnt" Debug
if exist Release\nul copy "hlp\Phasor.hlp" Release
if exist Release\nul copy "hlp\Phasor.cnt" Release
echo.
goto :done

:Error
echo hlp\Phasor.hpj(1) : error: Problem encountered creating help file

:done
echo.
