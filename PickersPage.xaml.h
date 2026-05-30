#pragma once
#include <vector>
#include <string>
#include <chrono>
#include <filesystem>
#include "FileItem.h"
#include "ExplorerItem.h"
#include "PickersPage.g.h"

namespace winrt::MetaScrub::implementation
{
    struct PickersPage : PickersPageT<PickersPage>
    {
        PickersPage();

        // Single File Picker Click Handlers
        void OnSinglePickerClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        // Multi File Picker Click Handlers
        void OnMultiPickerClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void OnMultiClearClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void OnMultiSelectionChanged(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::Controls::SelectionChangedEventArgs const& e);

        // Folder Picker Click Handlers
        void OnFolderPickerClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void OnFolderSearchTextChanged(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::Controls::TextChangedEventArgs const& e);

        void OnFolderSortChanged(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::Controls::SelectionChangedEventArgs const& e);

        // Save Picker Handlers
        void OnSaveTypeChanged(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::Controls::SelectionChangedEventArgs const& e);

        void OnSaveFileClick(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

    private:
        // Asynchronous coroutine helper methods
        winrt::fire_and_forget OnSinglePickerClickAsync();
        winrt::fire_and_forget OnMultiPickerClickAsync();
        winrt::fire_and_forget OnFolderPickerClickAsync();
        winrt::fire_and_forget OnSaveFileClickAsync();

        // Helper methods
        HWND GetWindowHandle();
        std::wstring FormatFileSize(uintmax_t bytes);
        winrt::Windows::Foundation::IAsyncAction LoadTextPreview(winrt::Windows::Storage::StorageFile file);
        void RefreshFolderListView();

        // State members
        winrt::Windows::Foundation::Collections::IObservableVector<winrt::Windows::Foundation::IInspectable> m_multiFilesList;
        winrt::Windows::Foundation::Collections::IObservableVector<winrt::Windows::Foundation::IInspectable> m_folderItemsList;
        std::vector<winrt::MetaScrub::ExplorerItem> m_allExplorerItems; // For local search/sort filtering
        winrt::Windows::Storage::StorageFolder m_currentFolder{ nullptr };
    };
}

namespace winrt::MetaScrub::factory_implementation
{
    struct PickersPage : PickersPageT<PickersPage, implementation::PickersPage>
    {
    };
}
