# Microsoft Developer Studio Generated NMAKE File, Based on Phasor.dsp
!IF "$(CFG)" == ""
CFG=Phasor - Win32 Debug
!MESSAGE No configuration specified. Defaulting to Phasor - Win32 Debug.
!ENDIF 

!IF "$(CFG)" != "Phasor - Win32 Release" && "$(CFG)" != "Phasor - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Phasor.mak" CFG="Phasor - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Phasor - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "Phasor - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 

!IF  "$(CFG)" == "Phasor - Win32 Release"

OUTDIR=.\Release
INTDIR=.\Release
# Begin Custom Macros
OutDir=.\Release
# End Custom Macros

ALL : ".\Release\Phasor.hlp" "$(OUTDIR)\Phasor.exe"


CLEAN :
	-@erase "$(INTDIR)\DialogCall.obj"
	-@erase "$(INTDIR)\DialogCommon.obj"
	-@erase "$(INTDIR)\DialogCommonTeeDesign.obj"
	-@erase "$(INTDIR)\DialogFields.obj"
	-@erase "$(INTDIR)\DialogMMA.obj"
	-@erase "$(INTDIR)\DialogModes.obj"
	-@erase "$(INTDIR)\DialogPhasing.obj"
	-@erase "$(INTDIR)\DialogPiDesign.obj"
	-@erase "$(INTDIR)\DialogRunOnce.obj"
	-@erase "$(INTDIR)\DialogTeeDesign.obj"
	-@erase "$(INTDIR)\DialogTline.obj"
	-@erase "$(INTDIR)\DialogZeroDegPhaseDesign.obj"
	-@erase "$(INTDIR)\MainFrm.obj"
	-@erase "$(INTDIR)\Pages.obj"
	-@erase "$(INTDIR)\Phasor.obj"
	-@erase "$(INTDIR)\Phasor.pch"
	-@erase "$(INTDIR)\Phasor.res"
	-@erase "$(INTDIR)\PhasorComponent.obj"
	-@erase "$(INTDIR)\PhasorDoc.obj"
	-@erase "$(INTDIR)\PhasorType.obj"
	-@erase "$(INTDIR)\PhasorView.obj"
	-@erase "$(INTDIR)\Properties.obj"
	-@erase "$(INTDIR)\StdAfx.obj"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(OUTDIR)\Phasor.exe"
	-@erase ".\Release\Phasor.hlp"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /Gr /MT /W3 /GX /O2 /Ob2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /Fp"$(INTDIR)\Phasor.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

.c{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.c{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

MTL=midl.exe
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32 
RSC=rc.exe
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Phasor.res" /d "NDEBUG" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Phasor.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=/nologo /subsystem:windows /incremental:no /pdb:"$(OUTDIR)\Phasor.pdb" /machine:I386 /out:"$(OUTDIR)\Phasor.exe" 
LINK32_OBJS= \
	"$(INTDIR)\DialogCall.obj" \
	"$(INTDIR)\DialogCommon.obj" \
	"$(INTDIR)\DialogCommonTeeDesign.obj" \
	"$(INTDIR)\DialogFields.obj" \
	"$(INTDIR)\DialogMMA.obj" \
	"$(INTDIR)\DialogModes.obj" \
	"$(INTDIR)\DialogPhasing.obj" \
	"$(INTDIR)\DialogPiDesign.obj" \
	"$(INTDIR)\DialogRunOnce.obj" \
	"$(INTDIR)\DialogTeeDesign.obj" \
	"$(INTDIR)\DialogTline.obj" \
	"$(INTDIR)\DialogZeroDegPhaseDesign.obj" \
	"$(INTDIR)\MainFrm.obj" \
	"$(INTDIR)\Pages.obj" \
	"$(INTDIR)\Phasor.obj" \
	"$(INTDIR)\PhasorComponent.obj" \
	"$(INTDIR)\PhasorDoc.obj" \
	"$(INTDIR)\PhasorType.obj" \
	"$(INTDIR)\PhasorView.obj" \
	"$(INTDIR)\Properties.obj" \
	"$(INTDIR)\StdAfx.obj" \
	"$(INTDIR)\Phasor.res"

"$(OUTDIR)\Phasor.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Phasor - Win32 Debug"

OUTDIR=.\Debug
INTDIR=.\Debug
# Begin Custom Macros
OutDir=.\Debug
# End Custom Macros

ALL : ".\Debug\Phasor.hlp" "$(OUTDIR)\Phasor.exe"


CLEAN :
	-@erase "$(INTDIR)\DialogCall.obj"
	-@erase "$(INTDIR)\DialogCommon.obj"
	-@erase "$(INTDIR)\DialogCommonTeeDesign.obj"
	-@erase "$(INTDIR)\DialogFields.obj"
	-@erase "$(INTDIR)\DialogMMA.obj"
	-@erase "$(INTDIR)\DialogModes.obj"
	-@erase "$(INTDIR)\DialogPhasing.obj"
	-@erase "$(INTDIR)\DialogPiDesign.obj"
	-@erase "$(INTDIR)\DialogRunOnce.obj"
	-@erase "$(INTDIR)\DialogTeeDesign.obj"
	-@erase "$(INTDIR)\DialogTline.obj"
	-@erase "$(INTDIR)\DialogZeroDegPhaseDesign.obj"
	-@erase "$(INTDIR)\MainFrm.obj"
	-@erase "$(INTDIR)\Pages.obj"
	-@erase "$(INTDIR)\Phasor.obj"
	-@erase "$(INTDIR)\Phasor.pch"
	-@erase "$(INTDIR)\Phasor.res"
	-@erase "$(INTDIR)\PhasorComponent.obj"
	-@erase "$(INTDIR)\PhasorDoc.obj"
	-@erase "$(INTDIR)\PhasorType.obj"
	-@erase "$(INTDIR)\PhasorView.obj"
	-@erase "$(INTDIR)\Properties.obj"
	-@erase "$(INTDIR)\StdAfx.obj"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(INTDIR)\vc60.pdb"
	-@erase "$(OUTDIR)\Phasor.exe"
	-@erase "$(OUTDIR)\Phasor.ilk"
	-@erase "$(OUTDIR)\Phasor.pdb"
	-@erase ".\Debug\Phasor.hlp"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /Fp"$(INTDIR)\Phasor.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

.c{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.c{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

MTL=midl.exe
MTL_PROJ=/nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32 
RSC=rc.exe
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Phasor.res" /d "_DEBUG" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Phasor.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=/nologo /subsystem:windows /incremental:yes /pdb:"$(OUTDIR)\Phasor.pdb" /debug /machine:I386 /out:"$(OUTDIR)\Phasor.exe" /pdbtype:sept 
LINK32_OBJS= \
	"$(INTDIR)\DialogCall.obj" \
	"$(INTDIR)\DialogCommon.obj" \
	"$(INTDIR)\DialogCommonTeeDesign.obj" \
	"$(INTDIR)\DialogFields.obj" \
	"$(INTDIR)\DialogMMA.obj" \
	"$(INTDIR)\DialogModes.obj" \
	"$(INTDIR)\DialogPhasing.obj" \
	"$(INTDIR)\DialogPiDesign.obj" \
	"$(INTDIR)\DialogRunOnce.obj" \
	"$(INTDIR)\DialogTeeDesign.obj" \
	"$(INTDIR)\DialogTline.obj" \
	"$(INTDIR)\DialogZeroDegPhaseDesign.obj" \
	"$(INTDIR)\MainFrm.obj" \
	"$(INTDIR)\Pages.obj" \
	"$(INTDIR)\Phasor.obj" \
	"$(INTDIR)\PhasorComponent.obj" \
	"$(INTDIR)\PhasorDoc.obj" \
	"$(INTDIR)\PhasorType.obj" \
	"$(INTDIR)\PhasorView.obj" \
	"$(INTDIR)\Properties.obj" \
	"$(INTDIR)\StdAfx.obj" \
	"$(INTDIR)\Phasor.res"

"$(OUTDIR)\Phasor.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 


!IF "$(NO_EXTERNAL_DEPS)" != "1"
!IF EXISTS("Phasor.dep")
!INCLUDE "Phasor.dep"
!ELSE 
!MESSAGE Warning: cannot find "Phasor.dep"
!ENDIF 
!ENDIF 


!IF "$(CFG)" == "Phasor - Win32 Release" || "$(CFG)" == "Phasor - Win32 Debug"
SOURCE=.\DialogCall.cpp

"$(INTDIR)\DialogCall.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogCommon.cpp

"$(INTDIR)\DialogCommon.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogCommonTeeDesign.cpp

"$(INTDIR)\DialogCommonTeeDesign.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogFields.cpp

"$(INTDIR)\DialogFields.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogMMA.cpp

"$(INTDIR)\DialogMMA.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogModes.cpp

"$(INTDIR)\DialogModes.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogPhasing.cpp

"$(INTDIR)\DialogPhasing.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogPiDesign.cpp

"$(INTDIR)\DialogPiDesign.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogRunOnce.cpp

"$(INTDIR)\DialogRunOnce.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogTeeDesign.cpp

"$(INTDIR)\DialogTeeDesign.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogTline.cpp

"$(INTDIR)\DialogTline.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\DialogZeroDegPhaseDesign.cpp

"$(INTDIR)\DialogZeroDegPhaseDesign.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\MainFrm.cpp

"$(INTDIR)\MainFrm.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\Pages.cpp

"$(INTDIR)\Pages.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\Phasor.cpp

"$(INTDIR)\Phasor.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\hlp\Phasor.hpj

!IF  "$(CFG)" == "Phasor - Win32 Release"

OutDir=.\Release
ProjDir=.
TargetName=Phasor
InputPath=.\hlp\Phasor.hpj
USERDEP__PHASO="$(ProjDir)\hlp\AfxCore.rtf"	"$(ProjDir)\hlp\AfxPrint.rtf"	

"$(INTDIR)\Phasor.hlp" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)" $(USERDEP__PHASO)
	<<tempfile.bat 
	@echo off 
	call "$(ProjDir)\makehelp.bat"
<< 
	

!ELSEIF  "$(CFG)" == "Phasor - Win32 Debug"

OutDir=.\Debug
ProjDir=.
TargetName=Phasor
InputPath=.\hlp\Phasor.hpj
USERDEP__PHASO="$(ProjDir)\hlp\AfxCore.rtf"	"$(ProjDir)\hlp\AfxPrint.rtf"	

"$(INTDIR)\Phasor.hlp" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)" $(USERDEP__PHASO)
	<<tempfile.bat 
	@echo off 
	call "$(ProjDir)\makehelp.bat"
<< 
	

!ENDIF 

SOURCE=.\Phasor.rc

"$(INTDIR)\Phasor.res" : $(SOURCE) "$(INTDIR)"
	$(RSC) $(RSC_PROJ) $(SOURCE)


SOURCE=.\PhasorComponent.cpp

"$(INTDIR)\PhasorComponent.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\PhasorDoc.cpp

"$(INTDIR)\PhasorDoc.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\PhasorType.cpp

"$(INTDIR)\PhasorType.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\PhasorView.cpp

"$(INTDIR)\PhasorView.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\Properties.cpp

"$(INTDIR)\Properties.obj" : $(SOURCE) "$(INTDIR)" "$(INTDIR)\Phasor.pch"


SOURCE=.\StdAfx.cpp

!IF  "$(CFG)" == "Phasor - Win32 Release"

CPP_SWITCHES=/nologo /Gr /MT /W3 /GX /O2 /Ob2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /Fp"$(INTDIR)\Phasor.pch" /Yc"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\StdAfx.obj"	"$(INTDIR)\Phasor.pch" : $(SOURCE) "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "Phasor - Win32 Debug"

CPP_SWITCHES=/nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /Fp"$(INTDIR)\Phasor.pch" /Yc"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\StdAfx.obj"	"$(INTDIR)\Phasor.pch" : $(SOURCE) "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ENDIF 


!ENDIF 

