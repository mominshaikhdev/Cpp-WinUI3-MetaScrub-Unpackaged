#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <unknwn.h>
#include <restrictederrorinfo.h>
#include <hstring.h>
#include <shobjidl.h>

#ifdef GetCurrentTime
#undef GetCurrentTime
#endif

// WinRT Foundation
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.ApplicationModel.Activation.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Pickers.h>
#include <winrt/Windows.Storage.FileProperties.h>
#include <winrt/Windows.Globalization.DateTimeFormatting.h>
#include <winrt/Microsoft.Windows.Storage.Pickers.h>

// WinUI 3
#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Composition.SystemBackdrops.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Interop.h>
#include <winrt/Microsoft.UI.Windowing.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Data.h>
#include <winrt/Microsoft.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Microsoft.UI.Xaml.Markup.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Navigation.h>
#include <winrt/Microsoft.UI.Xaml.Shapes.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <microsoft.ui.xaml.window.h>

// Undocumented Win32 Theme Preferences Enum
enum class PreferredAppMode
{
    Default,
    AllowDark,
    ForceDark,
    ForceLight,
    Max
};

// Fast direct Win32 logging APIs
#include <string>
inline void WriteLogDirect(const std::wstring& msg)
{
    HANDLE hFile = ::CreateFileW(L"crash_log.txt", FILE_APPEND_DATA, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile != INVALID_HANDLE_VALUE)
    {
        std::wstring entry = msg + L"\r\n";
        DWORD bytesWritten = 0;
        ::WriteFile(hFile, entry.c_str(), static_cast<DWORD>(entry.size() * sizeof(wchar_t)), &bytesWritten, NULL);
        ::CloseHandle(hFile);
    }
}

inline void WriteLogDirectA(const std::string& msg)
{
    HANDLE hFile = ::CreateFileW(L"crash_log.txt", FILE_APPEND_DATA, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile != INVALID_HANDLE_VALUE)
    {
        std::string entry = msg + "\r\n";
        DWORD bytesWritten = 0;
        ::WriteFile(hFile, entry.c_str(), static_cast<DWORD>(entry.size()), &bytesWritten, NULL);
        ::CloseHandle(hFile);
    }
}

// Custom Page Headers
#include <winrt/Microsoft.UI.Xaml.Media.Animation.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include "App.xaml.h"
#include "MainWindow.xaml.h"
#include "HomePage.xaml.h"
#include "AboutPage.xaml.h"
#include "SettingsPage.xaml.h"
#include "PickersPage.xaml.h"
#include "MetadataPage.xaml.h"
