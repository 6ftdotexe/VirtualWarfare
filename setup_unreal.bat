@echo off
setlocal
set "PROJECT=%~dp0VirtualWarfare.uproject"
if not exist "%PROJECT%" (echo [ERROR] Project not found.& exit /b 1)
set "UEBASE=C:\Program Files\Epic Games"
for /f "delims=" %%D in ('dir "%UEBASE%\UE_5.*" /ad /b /o:-n 2^>nul') do if not defined UEPATH set "UEPATH=%UEBASE%\%%D"
if not defined UEPATH (echo [ERROR] UE5 not found.& exit /b 1)
set "UVS=%UEPATH%\Engine\Binaries\Win64\UnrealVersionSelector.exe"
if not exist "%UVS%" (echo [ERROR] UnrealVersionSelector not found.& exit /b 1)
"%UVS%" /register
"%UVS%" "%PROJECT%" /projectfiles
where MSBuild >nul 2>&1 && for %%S in ("%~dp0*.sln") do MSBuild "%%~fS" /p:Configuration=DevelopmentEditor /p:Platform=Win64
echo Done. Open the .uproject in UE5.
