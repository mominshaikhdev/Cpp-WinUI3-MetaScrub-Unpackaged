@echo off
setlocal

:: Find the latest Visual Studio installation
set VSWHERE="C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist %VSWHERE% (
    echo ERROR: vswhere.exe not found. Is Visual Studio installed?
    exit /b 1
)

for /f "usebackq tokens=*" %%i in (`%VSWHERE% -latest -requires Microsoft.Component.MSBuild -property installationPath`) do (
    set VS_PATH=%%i
)

if not defined VS_PATH (
    echo ERROR: No Visual Studio installation found with MSBuild.
    exit /b 1
)

set MSBUILD="%VS_PATH%\MSBuild\Current\Bin\MSBuild.exe"
if not exist %MSBUILD% (
    echo ERROR: MSBuild.exe not found at: %MSBUILD%
    exit /b 1
)

echo Using MSBuild: %MSBUILD%
echo.

%MSBUILD% "%~dp0MetaScrub.sln" ^
    /p:Configuration=Debug ^
    /p:Platform=x64 ^
    /t:Build ^
    /m ^
    /nologo ^
    /v:minimal

if %ERRORLEVEL% equ 0 (
    echo.
    echo [POST-BUILD] Success! Created bin\x64\Debug\MetaScrub.exe
)

exit /b %ERRORLEVEL%
