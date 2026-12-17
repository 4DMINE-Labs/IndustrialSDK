@echo off
setlocal
cd /d "%~dp0"
cl /nologo /std:c11 /W4 /MT /I..\include preview.c ..\lib\MineUI.lib user32.lib gdi32.lib /Fe:..\bin\preview.exe
if errorlevel 1 exit /b 1
..\bin\preview.exe --test
exit /b %errorlevel%
