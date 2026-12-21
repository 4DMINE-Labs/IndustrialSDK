@echo off
setlocal
cd /d "%~dp0"
if not exist ..\include\MineUI.h goto incomplete
if not exist ..\lib\MineUI.lib goto incomplete
if not exist ..\bin\MineUI.dll goto incomplete
where cl >nul 2>&1 || goto tools
cl /nologo /std:c11 /W4 /MT /I..\include 01_HelloWorld\main.c ..\lib\MineUI.lib /Fe:..\bin\HelloWorld.exe
if errorlevel 1 exit /b 1
..\bin\HelloWorld.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c11 /W4 /MT /I..\include preview.c ..\lib\MineUI.lib user32.lib gdi32.lib /Fe:..\bin\preview.exe
if errorlevel 1 exit /b 1
..\bin\preview.exe --test
if errorlevel 1 exit /b 1
if /i not "%~1"=="--mfc" exit /b 0
rc /nologo /fo dialog.res 02_MFC_Theme\dialog.rc
if errorlevel 1 exit /b 1
cl /nologo /std:c++14 /EHsc /MT /DUNICODE /D_UNICODE /DNOMINMAX /I..\include 02_MFC_Theme\main.cpp dialog.res ..\lib\MineUI.lib /Fe:..\bin\MfcTheme.exe /link /MANIFEST:EMBED /SUBSYSTEM:WINDOWS /ENTRY:wWinMainCRTStartup
if errorlevel 1 exit /b 1
..\bin\MfcTheme.exe --test
if errorlevel 1 exit /b 1
rc /nologo /fo native.res 03_MFC_Native\native.rc
if errorlevel 1 exit /b 1
cl /nologo /std:c++14 /EHsc /MT /DUNICODE /D_UNICODE /DNOMINMAX /I..\include 03_MFC_Native\main.cpp native.res ..\lib\IndustrialMfc.lib /Fe:..\bin\NativeWorkspace.exe /link /MANIFEST:EMBED /SUBSYSTEM:WINDOWS /ENTRY:wWinMainCRTStartup
if errorlevel 1 exit /b 1
..\bin\NativeWorkspace.exe --test
exit /b %errorlevel%
:tools
echo Open an x64 Visual Studio Native Tools prompt to build these examples.
exit /b 2
:incomplete
echo Extract the entire SDK from https://github.com/4DMINE-Labs/IndustrialSDK/releases
exit /b 3
