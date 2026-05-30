# 🗂️ MetaScrub — Modern File Metadata Viewer, Editor & Purger

![WinUI 3](https://img.shields.io/badge/WinUI_3-Desktop-blue?logo=windows11)
![Language](https://img.shields.io/badge/Language-C%2B%2B_20-blueviolet)
![WASDK](https://img.shields.io/badge/Windows_App_SDK-2.1.3-green)
![vcpkg](https://img.shields.io/badge/vcpkg-Library_Managed-orange)
![License](https://img.shields.io/badge/License-MIT-yellow)

> [!IMPORTANT]
> **Quick Start**: Just download the zip from [Releases](https://github.com/mominshaikhdev/Cpp-WinUI3-MetaScrub-Unpackaged/releases) to your preferred location, extract it, and double-click `MetaScrub.exe` to run the application instantly!
>
> ⚠️ **Framework Dependent Runtime Requirement**: Because MetaScrub is a framework-dependent unpackaged WinUI 3 application, it requires the **Windows App SDK Runtime 2.1.3** (or later 2.1.x) to be installed on your system to run. You can download and install the official runtime from [Microsoft's Windows App SDK Downloads](https://learn.microsoft.com/en-us/windows/apps/windows-app-sdk/downloads) or by running:
> ```powershell
> winget install Microsoft.WindowsAppRuntime.2.1
> ```
> *Note: Please do **NOT** delete the precompiled layout files (`*.xbf`) or the resources index file (`resources.pri`), as they are mandatory for this unpackaged WinUI 3 desktop application to render layouts and assets correctly.*

**MetaScrub** is a professional-grade, high-performance **C++/WinUI 3 unpackaged** desktop application designed to view, edit, and remove metadata from any file on Earth.

Built using the advanced **Windows App SDK 2.1.x** storage picker APIs, MetaScrub features a gorgeous, fully-customized Fluent Design user interface. It integrates native C++ library integrations via **vcpkg** (Exiv2 and TagLib), programmatic shell integrations (Windows Property Store), NTFS Alternate Data Streams (ADS) clearing, and smooth Composition-thread animations.

---

## ✨ Features

### 🔍 Core Metadata Capabilities

| Feature | Description |
|---------|-------------|
| **🔍 View Metadata** | Inspect all embedded metadata in a single view: EXIF, IPTC, and XMP metadata (images); ID3v1, ID3v2, and Vorbis comments (audio); and native OS properties (documents and generic files). |
| **✏️ Edit Metadata** | Modify individual metadata tags (Title, Author/Artist, Album, Genre, Subject, Keywords, Comments) in-place with a clean responsive form, and save changes directly back to the file. |
| **🗑️ Nuclear Scrub** | Wipe all embedded EXIF, IPTC, XMP, audio tags, Windows Property Store entries, and NTFS Alternate Data Streams (such as Zone.Identifier / Mark of the Web) in one-click with confirmation safety dialogs. |

### 🔄 Persistent Selection & Studio Integration

- **💾 Global Persistent Selection**: Any file you select anywhere in the app (via Single Picker, Multi-File Picker, or local Folder Explorer) is automatically stored in a persistent global application state.
- **🎛️ Metadata Studio Auto-Population**: When you switch to the **Metadata Studio** page, your selected files are instantly and automatically populated across all tabs:
  - **View Metadata**: Instantly inspects the first selected file.
  - **Edit Metadata**: Pre-loads the first selected file, displaying a beautiful Target File info card (Name, Path, Size) and populating all editable fields.
  - **Remove Metadata**: Automatically queues all selected files for batch Nuclear Scrub.
- **📄 Single File Picker**: Pick any file with type filters, view its size, path, type, and date, and inspect its contents (with full text parsing for sources or rich dimension info for images).
- **📑 Multi-File Picker**: Selection queue with dynamic size calculations, aggregate batch file sizes, and list container item transitions.
- **📂 Folder Explorer**: Open local folders with directory picker, visual file/folder icons, live search filters, and multi-parameter sorting.
- **💾 Save Creator**: Interactive form to output documents (`.txt`, `.json`, `.csv`, `.md`) with detailed HRESULT-mapped diagnostics.

### 🖼️ Bing Daily Wallpaper & Visual Backdrop

- **🖼️ Auto-Fetching Daily Bing Wallpaper**: Programmatically retrieves the high-resolution desktop wallpaper directly from the Bing Image Archive on startup, extending seamlessly under the custom window boundaries (including the custom title bar).
- **⏱️ Hourly Background Refresh**: Runs on an asynchronous background thread with a scheduler refreshing the background image every hour seamlessly, with zero-leak memory usage and a failsafe 3-second network timeout.
- **✨ Fluid Acrylic Blend**: Translucent layout overlay with premium 1000ms transition fade-ins that adjust opacities automatically to guarantee 100% text readability and high contrast, responsive to light and dark theme context switching.
- **💾 Offline Startup Caching**: Instantly loads the last successfully fetched wallpaper from a local disk cache (`bing_wallpaper.jpg`) *right upon launching it*, providing an immediate beautiful backdrop with 0ms visual lag while checking for updates asynchronously in the background.

---

## 🎨 UI, Design & Animation Deep-Dive

MetaScrub implements state-of-the-art native Windows UX patterns, paying careful attention to visual polish and nitty-gritty details:

### 🌑 Immersive Dark Theme Context Menus & Title Bar
The app natively forces dark mode onto the Win32 system context menus (the default window title bar right-click menu and standard menus) using undocumented ordinals from `uxtheme.dll`:
- **Ordinal 135 (`SetPreferredAppMode`)**: Forces dark application theme rendering context (`PreferredAppMode::ForceDark`).
- **Ordinal 133 (`AllowDarkModeForWindow`)**: Instructs the Win32 window manager to allow dark modes on the window frame.
- **Ordinal 136 (`FlushMenuThemes`)**: Forces instant redraws of active menus to reflect theme changes.

These APIs are loaded dynamically at runtime via `LoadLibraryExW` + `GetProcAddress` to prevent hard dependencies on specific Windows builds, and are fully synchronized with `DwmSetWindowAttribute(DWMWA_USE_IMMERSIVE_DARK_MODE)` and active transparent caption buttons.

### 🎥 Composition-Thread Micro-Animations
The app integrates **`Microsoft.UI.Composition`** APIs directly to provide premium, 60 FPS motion effects on the compositor thread:
- **Slide & Fade Page Entrances**: NavigationView page navigations animate using a custom cubic-bezier deceleration curve.
- **Staggered Card Entrances**: Staggered layout entrances (with custom millisecond delays) cascade cards when pages load.
- **Scale Button Pops**: Important actions (like "Scrub Metadata Now" and "Save Changes") animate with a spring-based scale pop when hovered or clicked.
- **Theme-Aware Button Customizations**: Fully custom title bar window buttons with transparency, active hover, and active press behaviors synced instantly with system color configurations.
- **Mica Backdrop**: Dynamic Mica translucent surface blending active desktop wallpaper into page backgrounds.
- **Compact Mode Spacing Tokens**: Toggle switch dynamically injects spacing density resource dictionaries (compact padding and card spacing tokens) and refreshes the XAML visual tree instantly.

### 📦 Zero-Bloat Standalone Binary Package & Raw Win32 Performance
To ensure maximum performance, instant startup, and a minimal distribution footprint, MetaScrub incorporates extreme C++ kernel optimizations:

- **🚀 Fast Kernel-Level Win32 Direct Logging**: Replaced slow C++ stream allocators (`std::wofstream`, `std::ofstream`) and intermediate string streams with direct raw Windows kernel system calls (`CreateFileW` + `WriteFile` with `FILE_APPEND_DATA`), creating an extremely fast, zero-allocation log writer for relative logging to `crash_log.txt` in the project root.
- **💅 Glassmorphic Success Banner & Auto-Dismiss Timer**: Saving notifications utilize an elegant, theme-harmonious glassmorphic banner (emerald-green semi-transparent accent background, solid high-contrast borders, dynamic entry animations). The success banner appears instantly on the very first click, and fades out/auto-collapses automatically after exactly 10 seconds.
- **💾 Intact Form Persistence**: When a metadata save completes, the newly written fields are automatically persisted in the textboxes without sufferance from background Windows indexing cache resets, ensuring that you see what you saved immediately and don't lose typed progress.
- **🖼️ Immersive Hourly Bing Wallpaper Backdrop**: The entire application (extending fully under the customized title bar) automatically queries the Bing Image Archive API at startup to fetch the daily high-resolution homepage wallpaper. An active background `DispatcherTimer` refreshes the image every single hour, fading it in with a gorgeous 800ms visual transition. A theme-aware translucent overlay blends the wallpaper seamlessly with Light/Dark system settings to maintain perfect contrast and readability.
- **Pure Standalone**: The final optimized production build package is ultra-lightweight and compact, containing only the pure `MetaScrub.exe` executable and native C++ metadata parsers (`exiv2.dll`, `tag.dll`, etc.) under 2 MB!

---

## 🔧 Prerequisites

| Requirement | Details |
|-------------|---------|
| **OS** | Windows 10 version 1809+ / Windows 11 |
| **IDE** | Visual Studio 2026 (Community / Professional / Enterprise) |
| **Workloads** | Desktop Development with C++ *(includes MSVC, Windows SDK)* |
| **vcpkg** | Local C++ library manager (installed and integrated via `vcpkg integrate install`) |

### 📦 NuGet Packages

| Package | Version | Purpose |
|---------|---------|---------|
| (None) | - | Native C++ layouts and helpers constructed with pure, standard WinUI 3 markup |
| `Microsoft.WindowsAppSDK` | 2.1.3 | WinUI 3 controls & Windowing APIs |
| `Microsoft.WindowsAppSDK.Runtime` | 2.1.3 | Runtime support broker |
| `Microsoft.WindowsAppSDK.WinUI` | 2.1.0 | Visual tree and layout framework |
| `Microsoft.Windows.CppWinRT` | 3.0.260520.1 | Modern C++ projection compiler |
| `Microsoft.Windows.SDK.BuildTools` | 10.0.28000.1839 | MSBuild compilers and packaging tools |

### 📚 vcpkg Packages
The following libraries must be compiled and integrated:
```cmd
vcpkg install exiv2[xmp]:x64-windows taglib:x64-windows
vcpkg integrate install
```

---

## 🛠️ Build & Configuration Instructions

### 💻 VS Community CLI Build Guide

To build this project completely from the Command Line Interface (CLI) using only the Visual Studio build tools, follow this comprehensive guide:

#### 1. Install NuGet Globally
To run nuget commands from any shell, install the NuGet CLI globally via the Windows Package Manager (`winget`):
```powershell
winget install Microsoft.NuGet --accept-source-agreements --accept-package-agreements
```

#### 2. Open Developer Command Prompt or Dev PowerShell
All CLI operations must run in a terminal where the Visual Studio development environment variables are active. Enforce this by running `vcvarsall.bat` or `Launch-VsDevShell`:

- **In CMD**:
  ```cmd
  call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
  ```
- **In PowerShell**:
  ```powershell
  & "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
  ```

#### 3. Step-by-Step Command Line Build Process

##### Step A: Setup vcpkg and Compile Dependencies
MetaScrub leverages **Exiv2** and **TagLib** for physical metadata parsing. If not already integrated, clone, bootstrap, and integrate vcpkg, then install compile targets:
```powershell
# Clone vcpkg to the root 'Prj' folder next to MetaScrub
git clone --depth 1 https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg.exe integrate install

# Install the metadata parser engines
.\vcpkg.exe install exiv2[xmp]:x64-windows taglib:x64-windows
```

##### Step B: Restore NuGet Packages
Navigate to the `MetaScrub` folder and restore packages.config dependencies:
```powershell
# Restore packages.config dependencies
nuget restore MetaScrub.sln
```

##### Step C: Build the Application via MSBuild CLI
Run MSBuild completely from the command line using the desired configuration.

- **For Debug Build (x64)**:
  ```powershell
  msbuild MetaScrub.sln /p:Configuration=Debug /p:Platform=x64 /t:Build /m /nologo /v:minimal
  ```

- **For Production Release Build (x64)**:
  ```powershell
  msbuild MetaScrub.sln /p:Configuration=Release /p:Platform=x64 /t:Build /m /nologo /v:minimal
  ```

The build outputs will be generated under `bin\x64\Debug\` or `bin\x64\Release\` respectively, as `MetaScrub.exe`.

### ⚡ Batch Build Scripts
- **`build.bat` (Debug)**: Automatically locates MSBuild, restores NuGet packages, and compiles the solution as **Debug | x64**.
- **`release.bat` (Release Build & Deep Cleanup)**: Builds the project under **Release | x64** optimization and performs a deep cleanup of unneeded temporary compile assets in both Debug and Release outputs for a clean, lean distribution under 2 MB.

---

## 📦 Standalone Distribution Contents

| File / Folder | Purpose |
|---------------|---------|
| `MetaScrub.exe` | Main application executable |
| `*.xbf` | Precompiled binary XAML layouts |
| `Microsoft.WindowsAppRuntime.Bootstrap.dll` | WASDK bootstrap initialization helper |
| `exiv2.dll` / `tag.dll` | Native C++ metadata engines (Exiv2 / TagLib) |
| `libexpatd.dll` / `zd.dll` / `exiv2.dll` | Native parsing engine runtimes |
| `app.ico` | Application icon asset |
| `resources.pri` | Application resources index |

---

## 📁 Project Structure

```
MetaScrub/                       # Root directory
├── MetaScrub.sln                    # Visual Studio solution
├── build.bat                        # Debug build script
├── release.bat                      # Release build + packaging script
├── README.md                        # This documentation
├── .gitignore
│
└── MetaScrub/                   # Application source
    ├── App.idl / .xaml / .xaml.cpp / .xaml.h
    ├── MainWindow.idl / .xaml / .xaml.cpp / .xaml.h
    ├── HomePage.idl / .xaml / .xaml.cpp / .xaml.h
    ├── AboutPage.idl / .xaml / .xaml.cpp / .xaml.h
    ├── SettingsPage.idl / .xaml / .xaml.cpp / .xaml.h
    ├── PickersPage.idl / .xaml / .xaml.cpp / .xaml.h
    │
    ├── MetadataPage.idl / .xaml / .xaml.cpp / .xaml.h  # Metadata UI Studio
    ├── MetadataEntry.h              # Metadata property model
    ├── MetadataHelper.h / .cpp      # Exiv2 + TagLib + Shell + ADS backend
    ├── AnimationHelper.h / .cpp     # Compositor micro-animations
    │
    ├── ExplorerItem.h               # Data model for folder explorer
    ├── FileItem.h                   # Data model for file list
    ├── main.cpp                     # Application entry point
    ├── pch.h / pch.cpp              # Precompiled header
    ├── app.manifest                 # DPI and long-path configurations
    ├── app.ico                      # Fluent application icon
    ├── Resource.rc                  # Resource configuration script
    ├── packages.config              # NuGet package manifest
    └── MetaScrub.vcxproj            # MSBuild C++ project file
```

---

## 📄 License

This project is licensed under the **MIT License**. See [LICENSE](LICENSE) for details.
