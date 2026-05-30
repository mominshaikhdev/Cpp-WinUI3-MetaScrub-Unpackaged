#pragma once
#include <vector>
#include <string>
#include <chrono>
#include <filesystem>
#include "MetadataEntry.h"
#include "FileItem.h"
#include "MetadataPage.g.h"

namespace winrt::MetaScrub::implementation
{
    struct MetadataPage : MetadataPageT<MetadataPage>
    {
        MetadataPage();

        // View Metadata Event Handlers
        void OnViewPickClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        // Edit Metadata Event Handlers
        void OnEditPickClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void OnEditSaveClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        // Remove All Metadata Event Handlers
        void OnRemovePickClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void OnRemoveScrubClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void OnRemoveClearClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

    private:
        // Asynchronous coroutines
        winrt::fire_and_forget OnViewPickClickAsync();
        winrt::fire_and_forget OnEditPickClickAsync();
        winrt::fire_and_forget OnEditSaveClickAsync();
        winrt::fire_and_forget OnRemovePickClickAsync();
        winrt::fire_and_forget OnRemoveScrubClickAsync();

        // UI Helpers
        HWND GetWindowHandle();
        std::wstring FormatFileSize(uintmax_t bytes);

        // Global Selection Persistence helpers
        winrt::fire_and_forget LoadFileMetadataForView(winrt::Windows::Storage::StorageFile file);
        winrt::fire_and_forget LoadFileMetadataForEdit(winrt::Windows::Storage::StorageFile file);
        winrt::fire_and_forget InitializeFromGlobalSelection();

        // Collections
        winrt::Windows::Foundation::Collections::IObservableVector<winrt::Windows::Foundation::IInspectable> m_viewMetadataList;
        winrt::Windows::Foundation::Collections::IObservableVector<winrt::Windows::Foundation::IInspectable> m_removeFilesList;

        // Loaded files state
        std::wstring m_viewLoadedPath;
        std::wstring m_editLoadedPath;
        int m_saveClickCount{ 0 };
        std::vector<winrt::Windows::Storage::StorageFile> m_filesToScrub;
    };
}

namespace winrt::MetaScrub::factory_implementation
{
    struct MetadataPage : MetadataPageT<MetadataPage, implementation::MetadataPage>
    {
    };
}
