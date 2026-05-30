#pragma once
#include <vector>
#include <winrt/Windows.Storage.h>
#include "App.g.h"

namespace winrt::MetaScrub::implementation
{
    struct App : AppT<App>
    {
        App();

        void OnLaunched(Microsoft::UI::Xaml::LaunchActivatedEventArgs const&);

        static HWND GetMainWindowHwnd() noexcept { return s_mainHwnd; }
        static void SetMainWindowHwnd(HWND hwnd) noexcept { s_mainHwnd = hwnd; }

        static std::vector<winrt::Windows::Storage::StorageFile> GetSelectedFiles() { return s_selectedFiles; }
        static void SetSelectedFiles(std::vector<winrt::Windows::Storage::StorageFile> files) { s_selectedFiles = std::move(files); }
        static void AddSelectedFile(winrt::Windows::Storage::StorageFile const& file) { s_selectedFiles.push_back(file); }
        static void ClearSelectedFiles() { s_selectedFiles.clear(); }

    private:
        winrt::Microsoft::UI::Xaml::Window m_window{ nullptr };
        static inline HWND s_mainHwnd{ nullptr };
        static inline std::vector<winrt::Windows::Storage::StorageFile> s_selectedFiles;
    };
}
