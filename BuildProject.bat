@echo off
echo Building DemoOceanTwin project...
"D:\Epic Games\UnrealEngine\UE_5.6\Engine\Build\BatchFiles\Build.bat" DemoOceanTwinEditor Win64 Development "%~dp0DemoOceanTwin.uproject" -waitmutex
if %ERRORLEVEL% EQU 0 (
    echo Build succeeded!
) else (
    echo Build failed with error code %ERRORLEVEL%
)
pause
