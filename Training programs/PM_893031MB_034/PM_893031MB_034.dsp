# Microsoft Developer Studio Project File - Name="PM_893031MB_034" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=PM_893031MB_034 - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "PM_893031MB_034.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "PM_893031MB_034.mak" CFG="PM_893031MB_034 - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "PM_893031MB_034 - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "PM_893031MB_034 - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""$/PM_893031MB_034", DVAAAAAA"
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "PM_893031MB_034 - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir ".\Release"
# PROP BASE Intermediate_Dir ".\Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ".\Release"
# PROP Intermediate_Dir ".\Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "PROGFLOW_REV#0x300" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /machine:I386
# ADD LINK32 Allegro.lib hndlrdrv.lib util500.lib TestMain.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /machine:I386
# Begin Custom Build - Copying PM_893031MB_034.DLL to Project Root Directory
ProjDir=.
TargetName=PM_893031MB_034
InputPath=.\Release\PM_893031MB_034.dll
SOURCE="$(InputPath)"

"$(TargetName).dll" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	copy $(InputPath) $(ProjDir) >NUL

# End Custom Build

!ELSEIF  "$(CFG)" == "PM_893031MB_034 - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir ".\Debug"
# PROP BASE Intermediate_Dir ".\Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ".\Debug"
# PROP Intermediate_Dir ".\Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "PROGFLOW_REV#0x300" /FR /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /debug /machine:I386
# ADD LINK32 Allegro_031.lib util500.lib TestMain.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /debug /machine:I386
# Begin Custom Build - Copying PM_893031MB_034.DLL to Project Root Directory
ProjDir=.
TargetName=PM_893031MB_034
InputPath=.\Debug\PM_893031MB_034.dll
SOURCE="$(InputPath)"

"$(TargetName).dll" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	copy $(InputPath) $(ProjDir) >NUL

# End Custom Build

!ENDIF 

# Begin Target

# Name "PM_893031MB_034 - Win32 Release"
# Name "PM_893031MB_034 - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;hpj;bat;for;f90"
# Begin Group "Test Functions"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\ADC_check.cpp
# End Source File
# Begin Source File

SOURCE=.\BEMF_threshold.cpp
# End Source File
# Begin Source File

SOURCE=.\BG_Trim.cpp
# End Source File
# Begin Source File

SOURCE=.\contact.cpp
# End Source File
# Begin Source File

SOURCE=.\Dead_Time.cpp
# End Source File
# Begin Source File

SOURCE=.\Misc_and_Lock_Trim.cpp
# End Source File
# Begin Source File

SOURCE=.\OCL_Trim.cpp
# End Source File
# Begin Source File

SOURCE=.\PLL_Trim.cpp
# End Source File
# Begin Source File

SOURCE=.\RDSon.cpp
# End Source File
# Begin Source File

SOURCE=.\scan_test.cpp
# End Source File
# Begin Source File

SOURCE=.\Supply_Leakage.cpp
# End Source File
# Begin Source File

SOURCE=.\TSD_threshold.cpp
# End Source File
# Begin Source File

SOURCE=.\UVLO_supplies.cpp
# End Source File
# Begin Source File

SOURCE=.\Zero_comps.cpp
# End Source File
# End Group
# Begin Group "Misc Stuff"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\AWG_patterns.cpp
# End Source File
# Begin Source File

SOURCE=.\PM_893031MB_034.cpp
# End Source File
# Begin Source File

SOURCE=.\mclk_setup.cpp
# End Source File
# Begin Source File

SOURCE=.\Misc_Functions.cpp
# End Source File
# Begin Source File

SOURCE=.\resource_groups.cpp
# End Source File
# Begin Source File

SOURCE=.\scan_functions.cpp
# End Source File
# Begin Source File

SOURCE=.\ss_namearray.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl;fi;fd"
# Begin Source File

SOURCE=.\PM_893031MB_034.h
# End Source File
# Begin Source File

SOURCE=.\PM_893031MB_034_Awg.h
# End Source File
# Begin Source File

SOURCE=.\externs.h
# End Source File
# Begin Source File

SOURCE=.\global_vars.h
# End Source File
# Begin Source File

SOURCE=.\includes.h
# End Source File
# Begin Source File

SOURCE=.\prototype.h
# End Source File
# Begin Source File

SOURCE=.\scan.h
# End Source File
# Begin Source File

SOURCE=.\serial.h
# End Source File
# End Group
# Begin Group "mbits"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Mbits.cpp
# End Source File
# Begin Source File

SOURCE=.\Mbits.h
# End Source File
# End Group
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;cnt;rtf;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\PM_893031MB_034.rc
# End Source File
# End Group
# Begin Group "Vec_PDS"

# PROP Default_Filter ""
# Begin Group "SCAN_Vec"

# PROP Default_Filter ""
# Begin Source File

SOURCE=".\76-2102_CONFIRM_DO_CARE.vec"
# End Source File
# Begin Source File

SOURCE=".\76-2102_CONFIRM_VERIFY.vec"
# End Source File
# Begin Source File

SOURCE=".\76-2102_CONFIRM_WRITE.vec"
# End Source File
# Begin Source File

SOURCE=".\76-2102_PROG_DO_CARE.vec"
# End Source File
# Begin Source File

SOURCE=".\76-2102_PROG_VERIFY.vec"
# End Source File
# Begin Source File

SOURCE=".\76-2102_PROG_WRITE.vec"
# End Source File
# End Group
# Begin Source File

SOURCE=.\PM_893031MB_034.pds
# End Source File
# Begin Source File

SOURCE=.\PM_893031MB_034.vec
# End Source File
# End Group
# Begin Source File

SOURCE=.\Program_Rev.txt
# End Source File
# End Target
# End Project
