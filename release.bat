@echo off
setlocal


echo   MetaScrub - Release Build + Clean Script

echo.


:: Step 1: Locate MSBuild via vswhere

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

echo [OK] Using MSBuild: %MSBUILD%
echo.


:: Step 2: Restore NuGet packages

echo [2/3] Restoring NuGet packages...
where nuget >nul 2>nul
if %ERRORLEVEL% equ 0 (
    nuget restore "%~dp0MetaScrub.sln"
) else if exist "%~dp0nuget.exe" (
    "%~dp0nuget.exe" restore "%~dp0MetaScrub.sln"
) else (
    if exist "%~dp0packages" (
        echo [WARN] nuget.exe not found, but packages/ folder already exists. Skipping restore...
    ) else (
        echo ERROR: nuget.exe not found and packages/ folder is missing.
        exit /b 1
    )
)
echo [OK] NuGet packages restored.
echo.

:: Step 3: Build Release | x64

echo [3/3] Building Release ^| x64...
%MSBUILD% "%~dp0MetaScrub.sln" ^
    /p:Configuration=Release ^
    /p:Platform=x64 ^
    /t:Build ^
    /m ^
    /nologo ^
    /v:minimal
if %ERRORLEVEL% neq 0 (
    echo ERROR: Build failed with exit code %ERRORLEVEL%.
    exit /b %ERRORLEVEL%
)
echo [OK] Release build succeeded.
echo.

echo [POST-BUILD] Success! Created bin\x64\Release\MetaScrub.exe
echo.


:: Step 4: Clean up unneeded build/rendering bloat

set RELEASE_DIR=%~dp0bin\x64\Release\

if not exist "%RELEASE_DIR%" (
    echo ERROR: Release output directory not found: %RELEASE_DIR%
    exit /b 1
)

:: Remove WebView2Loader.dll and any other WebView DLLs from the Release directory
if exist "%RELEASE_DIR%WebView2Loader.dll" (
    echo [INFO] Removing WebView2Loader.dll from Release folder...
    del /f /q "%RELEASE_DIR%WebView2Loader.dll"
)
if exist "%RELEASE_DIR%Microsoft.Web.WebView2.Core.dll" (
    echo [INFO] Removing Microsoft.Web.WebView2.Core.dll from Release folder...
    del /f /q "%RELEASE_DIR%Microsoft.Web.WebView2.Core.dll"
)
if exist "%RELEASE_DIR%Microsoft.Web.WebView2.Core.winmd" (
    echo [INFO] Removing Microsoft.Web.WebView2.Core.winmd from Release folder...
    del /f /q "%RELEASE_DIR%Microsoft.Web.WebView2.Core.winmd"
)

:: Remove unneeded compile-time files from the Release directory (priconfig.xml and MetaScrub.winmd)
if exist "%RELEASE_DIR%priconfig.xml" (
    echo [INFO] Removing priconfig.xml from Release folder...
    del /f /q "%RELEASE_DIR%priconfig.xml"
)
if exist "%RELEASE_DIR%MetaScrub.winmd" (
    echo [INFO] Removing MetaScrub.winmd from Release folder...
    del /f /q "%RELEASE_DIR%MetaScrub.winmd"
)

:: Clean up Debug directory as well to remove WebView2 and unneeded compile-time files
set DEBUG_DIR=%~dp0bin\x64\Debug\
if exist "%DEBUG_DIR%WebView2Loader.dll" (
    echo [INFO] Removing WebView2Loader.dll from Debug folder...
    del /f /q "%DEBUG_DIR%WebView2Loader.dll"
)
if exist "%DEBUG_DIR%Microsoft.Web.WebView2.Core.dll" (
    echo [INFO] Removing Microsoft.Web.WebView2.Core.dll from Debug folder...
    del /f /q "%DEBUG_DIR%Microsoft.Web.WebView2.Core.dll"
)
if exist "%DEBUG_DIR%Microsoft.Web.WebView2.Core.winmd" (
    echo [INFO] Removing Microsoft.Web.WebView2.Core.winmd from Debug folder...
    del /f /q "%DEBUG_DIR%Microsoft.Web.WebView2.Core.winmd"
)
if exist "%DEBUG_DIR%priconfig.xml" (
    echo [INFO] Removing priconfig.xml from Debug folder...
    del /f /q "%DEBUG_DIR%priconfig.xml"
)
if exist "%DEBUG_DIR%MetaScrub.winmd" (
    echo [INFO] Removing MetaScrub.winmd from Debug folder...
    del /f /q "%DEBUG_DIR%MetaScrub.winmd"
)

echo.

echo   SUCCESS! Release build completed:
echo   %RELEASE_DIR%

echo.

exit /b 0
