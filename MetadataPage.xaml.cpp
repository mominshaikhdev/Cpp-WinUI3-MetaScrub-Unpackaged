#include "pch.h"
#include "MetadataPage.xaml.h"
#include "MetadataHelper.h"
#include "AnimationHelper.h"
#include "App.xaml.h"

#include "MetadataPage.xaml.g.h"

#include <sstream>
#include <fstream>
#include <iomanip>
#include <algorithm>

#include <winrt/Windows.Globalization.DateTimeFormatting.h>
#include <winrt/Microsoft.UI.h>
#include <winrt/Microsoft.Windows.Storage.Pickers.h>
#include <winrt/Windows.Storage.h>

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Xaml::Media;
using namespace Windows::Storage;
using namespace Microsoft::Windows::Storage::Pickers;
using namespace Windows::Foundation;
using namespace Windows::Foundation::Collections;

namespace winrt::MetaScrub::implementation
{
    static winrt::Microsoft::UI::Xaml::Media::Geometry parseGeometry(std::wstring_view figures) {
        std::wstring xaml = L"<PathGeometry xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' Figures='" + std::wstring(figures) + L"' />";
        return winrt::Microsoft::UI::Xaml::Markup::XamlReader::Load(xaml).as<winrt::Microsoft::UI::Xaml::Media::Geometry>();
    }

    template <typename D, typename... I>
    void MetadataPageT<D, I...>::InitializeComponent()
    {
        if (!_contentLoaded)
        {
            _contentLoaded = true;
            ::winrt::Windows::Foundation::Uri resourceLocator{ L"ms-appx:///MetadataPage.xaml" };
            ::winrt::Microsoft::UI::Xaml::Application::LoadComponent(*this, resourceLocator);
            
            if (auto root = this->Content().try_as<::winrt::Microsoft::UI::Xaml::FrameworkElement>())
            {
                _MetadataPivot = root.FindName(L"MetadataPivot").try_as<::winrt::Microsoft::UI::Xaml::Controls::Pivot>();
                
                // View Tab
                _ViewPickButton = root.FindName(L"ViewPickButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _ViewInfoCard = root.FindName(L"ViewInfoCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
                _ViewFileName = root.FindName(L"ViewFileName").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _ViewFilePath = root.FindName(L"ViewFilePath").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _ViewFileSize = root.FindName(L"ViewFileSize").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _ViewNoFileCard = root.FindName(L"ViewNoFileCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
                _ViewMetadataListView = root.FindName(L"ViewMetadataListView").try_as<::winrt::Microsoft::UI::Xaml::Controls::ListView>();
                _ViewPlaceholder = root.FindName(L"ViewPlaceholder").try_as<::winrt::Microsoft::UI::Xaml::Controls::Grid>();

                // Edit Tab
                _EditPickButton = root.FindName(L"EditPickButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _EditSaveButton = root.FindName(L"EditSaveButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _EditStatusCard = root.FindName(L"EditStatusCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
                _EditStatusIcon = root.FindName(L"EditStatusIcon").try_as<::winrt::Microsoft::UI::Xaml::Controls::PathIcon>();
                _EditStatusText = root.FindName(L"EditStatusText").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _EditFieldsScrollViewer = root.FindName(L"EditFieldsScrollViewer").try_as<::winrt::Microsoft::UI::Xaml::Controls::ScrollViewer>();
                _EditTitleBox = root.FindName(L"EditTitleBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _EditAuthorBox = root.FindName(L"EditAuthorBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _EditAlbumBox = root.FindName(L"EditAlbumBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _EditGenreBox = root.FindName(L"EditGenreBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _EditSubjectBox = root.FindName(L"EditSubjectBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _EditKeywordsBox = root.FindName(L"EditKeywordsBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _EditCommentsBox = root.FindName(L"EditCommentsBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _EditPlaceholder = root.FindName(L"EditPlaceholder").try_as<::winrt::Microsoft::UI::Xaml::Controls::Grid>();
                _EditInfoCard = root.FindName(L"EditInfoCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
                _EditFileName = root.FindName(L"EditFileName").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _EditFilePath = root.FindName(L"EditFilePath").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _EditFileSize = root.FindName(L"EditFileSize").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();

                // Remove Tab
                _RemovePickButton = root.FindName(L"RemovePickButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _RemoveClearButton = root.FindName(L"RemoveClearButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _RemoveListView = root.FindName(L"RemoveListView").try_as<::winrt::Microsoft::UI::Xaml::Controls::ListView>();
                _RemovePlaceholder = root.FindName(L"RemovePlaceholder").try_as<::winrt::Microsoft::UI::Xaml::Controls::Grid>();
                _RemoveScrubButton = root.FindName(L"RemoveScrubButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _RemoveReportCard = root.FindName(L"RemoveReportCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
                _RemoveSuccessCount = root.FindName(L"RemoveSuccessCount").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _RemoveFailCount = root.FindName(L"RemoveFailCount").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _RemoveNoReportCard = root.FindName(L"RemoveNoReportCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
            }
        }
    }

    template <typename D, typename... I>
    void MetadataPageT<D, I...>::Connect(int32_t, IInspectable const&)
    {
        _contentLoaded = true;
    }

    template <typename D, typename... I>
    ::winrt::Microsoft::UI::Xaml::Markup::IComponentConnector MetadataPageT<D, I...>::GetBindingConnector(int32_t, IInspectable const&)
    {
        return nullptr;
    }

    template <typename D, typename... I>
    void MetadataPageT<D, I...>::UnloadObject(::winrt::Microsoft::UI::Xaml::DependencyObject const&)
    {
    }

    template <typename D, typename... I>
    void MetadataPageT<D, I...>::DisconnectUnloadedObject(int32_t)
    {
    }

    template struct MetadataPageT<struct MetadataPage>;
}

namespace winrt::MetaScrub::implementation
{
    MetadataPage::MetadataPage() :
        m_viewMetadataList(winrt::single_threaded_observable_vector<IInspectable>()),
        m_removeFilesList(winrt::single_threaded_observable_vector<IInspectable>())
    {
        InitializeComponent();

        // Bind ListView collections
        if (auto viewListView = ViewMetadataListView())
        {
            viewListView.ItemsSource(m_viewMetadataList);
        }
        if (auto removeListView = RemoveListView())
        {
            removeListView.ItemsSource(m_removeFilesList);
        }

        // Connect button click event handlers
        if (auto viewPickButton = ViewPickButton())
        {
            viewPickButton.Click([this](auto const& sender, auto const& e) { OnViewPickClick(sender, e); });
            viewPickButton.PointerEntered([this](auto const&, auto const&) {
                AnimationHelper::AnimateScalePop(ViewPickButton());
            });
        }
        if (auto editPickButton = EditPickButton())
        {
            editPickButton.Click([this](auto const& sender, auto const& e) { OnEditPickClick(sender, e); });
            editPickButton.PointerEntered([this](auto const&, auto const&) {
                AnimationHelper::AnimateScalePop(EditPickButton());
            });
        }
        if (auto editSaveButton = EditSaveButton())
        {
            editSaveButton.Click([this](auto const& sender, auto const& e) { OnEditSaveClick(sender, e); });
            editSaveButton.PointerEntered([this](auto const&, auto const&) {
                AnimationHelper::AnimateScalePop(EditSaveButton());
            });
        }
        if (auto removePickButton = RemovePickButton())
        {
            removePickButton.Click([this](auto const& sender, auto const& e) { OnRemovePickClick(sender, e); });
            removePickButton.PointerEntered([this](auto const&, auto const&) {
                AnimationHelper::AnimateScalePop(RemovePickButton());
            });
        }
        if (auto removeScrubButton = RemoveScrubButton())
        {
            removeScrubButton.Click([this](auto const& sender, auto const& e) { OnRemoveScrubClick(sender, e); });
            removeScrubButton.PointerEntered([this](auto const&, auto const&) {
                AnimationHelper::AnimateScalePop(RemoveScrubButton());
            });
        }
        if (auto removeClearButton = RemoveClearButton())
        {
            removeClearButton.Click([this](auto const& sender, auto const& e) { OnRemoveClearClick(sender, e); });
            removeClearButton.PointerEntered([this](auto const&, auto const&) {
                AnimationHelper::AnimateScalePop(RemoveClearButton());
            });
        }

        // Initialize state from global persistent selections
        InitializeFromGlobalSelection();
    }

    HWND MetadataPage::GetWindowHandle()
    {
        if (HWND hwnd = App::GetMainWindowHwnd()) return hwnd;
        if (HWND hwnd = ::GetActiveWindow()) return hwnd;
        return ::GetForegroundWindow();
    }

    std::wstring MetadataPage::FormatFileSize(uintmax_t bytes)
    {
        const wchar_t* units[] = { L"B", L"KB", L"MB", L"GB", L"TB" };
        int unitIndex = 0;
        double size = static_cast<double>(bytes);
        while (size >= 1024.0 && unitIndex < 4) {
            size /= 1024.0;
            unitIndex++;
        }
        std::wstringstream ss;
        if (unitIndex == 0) ss << bytes << L" " << units[unitIndex];
        else ss << std::fixed << std::setprecision(1) << size << L" " << units[unitIndex];
        return ss.str();
    }

    // TAB 1: View Metadata
    
    void MetadataPage::OnViewPickClick(IInspectable const&, RoutedEventArgs const&)
    {
        OnViewPickClickAsync();
    }

    winrt::fire_and_forget MetadataPage::OnViewPickClickAsync()
    {
        try
        {
            HWND hwnd = GetWindowHandle();
            winrt::Microsoft::UI::WindowId windowId = winrt::Microsoft::UI::GetWindowIdFromWindow(hwnd);
            
            FileOpenPicker picker(windowId);
            picker.SuggestedStartLocation(PickerLocationId::ComputerFolder);
            picker.FileTypeFilter().Append(L"*");

            PickFileResult pickerResult = co_await picker.PickSingleFileAsync();
            if (pickerResult)
            {
                hstring path = pickerResult.Path();
                StorageFile file = co_await StorageFile::GetFileFromPathAsync(path);
                
                // Keep it in global selection so it persists across page switches
                winrt::MetaScrub::implementation::App::ClearSelectedFiles();
                winrt::MetaScrub::implementation::App::AddSelectedFile(file);

                LoadFileMetadataForView(file);
            }
        }
        catch (...) {}
    }

    // TAB 2: Edit Metadata

    void MetadataPage::OnEditPickClick(IInspectable const&, RoutedEventArgs const&)
    {
        OnEditPickClickAsync();
    }

    winrt::fire_and_forget MetadataPage::OnEditPickClickAsync()
    {
        try
        {
            HWND hwnd = GetWindowHandle();
            winrt::Microsoft::UI::WindowId windowId = winrt::Microsoft::UI::GetWindowIdFromWindow(hwnd);
            
            FileOpenPicker picker(windowId);
            picker.SuggestedStartLocation(PickerLocationId::ComputerFolder);
            picker.FileTypeFilter().Append(L"*");

            PickFileResult pickerResult = co_await picker.PickSingleFileAsync();
            if (pickerResult)
            {
                hstring path = pickerResult.Path();
                StorageFile file = co_await StorageFile::GetFileFromPathAsync(path);

                winrt::MetaScrub::implementation::App::ClearSelectedFiles();
                winrt::MetaScrub::implementation::App::AddSelectedFile(file);

                LoadFileMetadataForEdit(file);
            }
        }
        catch (...) {}
    }

    void MetadataPage::OnEditSaveClick(IInspectable const&, RoutedEventArgs const&)
    {
        OnEditSaveClickAsync();
    }

    winrt::fire_and_forget MetadataPage::OnEditSaveClickAsync()
    {
        if (m_editLoadedPath.empty())
        {
            co_return;
        }

        // Cache the DispatcherQueue on the UI thread before background thread switching
        auto dispatcherQueue = this->DispatcherQueue();

        try
        {
            EditSaveButton().IsEnabled(false);
            EditSaveButton().Content(box_value(L"Saving..."));

            // Read all fields from UI controls on the main UI thread
            hstring titleVal = EditTitleBox().Text();
            hstring authorVal = EditAuthorBox().Text();
            hstring albumVal = EditAlbumBox().Text();
            hstring genreVal = EditGenreBox().Text();
            hstring subjectVal = EditSubjectBox().Text();
            hstring keywordsVal = EditKeywordsBox().Text();
            hstring commentsVal = EditCommentsBox().Text();

            std::wstring editLoadedPath = m_editLoadedPath;
            m_saveClickCount++;
            int currentClickCount = m_saveClickCount;

            // Switch to a background thread to do raw file writing asynchronously
            co_await winrt::resume_background();

            std::vector<MetadataHelper::TagEntry> tags;

            auto addTag = [&](const std::wstring& category, const std::wstring& key, const hstring& value) {
                
                MetadataHelper::TagEntry entry;
                entry.category = category;
                entry.key = key;
                entry.value = value.c_str();
                entry.editable = true;
                tags.push_back(entry);
            };

            // Populate Audio or Image EXIF tags, and Shell properties
            std::wstring ext = std::filesystem::path(editLoadedPath).extension().wstring();
            std::wstring lower = ext;
            std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

            if (lower == L".mp3" || lower == L".flac" || lower == L".wav" || lower == L".ogg" || lower == L".m4a")
            {
                addTag(L"Audio", L"Title", titleVal);
                addTag(L"Audio", L"Artist", authorVal);
                addTag(L"Audio", L"Album", albumVal);
                addTag(L"Audio", L"Genre", genreVal);
                addTag(L"Audio", L"Comment", commentsVal);
            }
            else if (lower == L".jpg" || lower == L".jpeg" || lower == L".png" || lower == L".tiff" || lower == L".webp")
            {
                addTag(L"EXIF", L"Exif.Image.ImageDescription", titleVal);
                addTag(L"EXIF", L"Exif.Image.Artist", authorVal);
                addTag(L"EXIF", L"Exif.Photo.UserComment", commentsVal);
            }

            // Always add shell tags
            addTag(L"Shell", L"Title", titleVal);
            addTag(L"Shell", L"Author", authorVal);
            addTag(L"Shell", L"Comment", commentsVal);
            addTag(L"Shell", L"Subject", subjectVal);
            addTag(L"Shell", L"Keywords", keywordsVal);

            bool success = MetadataHelper::WriteMetadata(editLoadedPath, tags);

            // Fetch the updated storage file to reload the View Metadata tab
            winrt::Windows::Storage::StorageFile file = nullptr;
            try
            {
                file = co_await winrt::Windows::Storage::StorageFile::GetFileFromPathAsync(editLoadedPath);
            }
            catch (...) {}

            // Switch back to the UI thread to update the interface beautifully
            dispatcherQueue.TryEnqueue([this, success, file, currentClickCount, dispatcherQueue]() {
                // Re-enable the save button and restore its standard text
                EditSaveButton().IsEnabled(true);
                EditSaveButton().Content(box_value(L"Save Changes"));

                if (success && file)
                {
                    LoadFileMetadataForView(file);
                }

                // Show status banner instantly on first click
                EditStatusCard().Visibility(Visibility::Visible);
                if (success)
                {
                    // Beautiful glassmorphic Emerald green styling with a 4px left accent border (24% opacity)
                    EditStatusCard().Background(SolidColorBrush(Windows::UI::Color{ 60, 46, 204, 113 })); // 24% opacity emerald green
                    EditStatusCard().BorderBrush(SolidColorBrush(Windows::UI::Color{ 255, 46, 204, 113 })); // Solid emerald green border
                    EditStatusCard().BorderThickness(winrt::Microsoft::UI::Xaml::Thickness{ 4, 1, 1, 1 }); // Left accent strip
                    EditStatusIcon().Data(parseGeometry(L"M9 16.17L4.83 12l-1.42 1.41L9 19 21 7l-1.41-1.41z"));
                    EditStatusIcon().Foreground(SolidColorBrush(Windows::UI::Color{ 255, 46, 204, 113 }));
                    EditStatusText().Foreground(SolidColorBrush(Windows::UI::Color{ 255, 46, 204, 113 })); // Vibrant matching text
                    EditStatusText().Text(L"Changes saved successfully.");
                }
                else
                {
                    // Beautiful glassmorphic red styling with a 4px left accent border (24% opacity)
                    EditStatusCard().Background(SolidColorBrush(Windows::UI::Color{ 60, 231, 76, 60 })); // 24% opacity red
                    EditStatusCard().BorderBrush(SolidColorBrush(Windows::UI::Color{ 255, 231, 76, 60 })); // Solid red border
                    EditStatusCard().BorderThickness(winrt::Microsoft::UI::Xaml::Thickness{ 4, 1, 1, 1 }); // Left accent strip
                    EditStatusIcon().Data(parseGeometry(L"M12 2C6.48 2 2 6.48 2 12s4.48 10 10 10 10-4.48 10-10S17.52 2 12 2zm1 15h-2v-2h2v2zm0-4h-2V7h2v6z"));
                    EditStatusIcon().Foreground(SolidColorBrush(Windows::UI::Color{ 255, 231, 76, 60 }));
                    EditStatusText().Foreground(SolidColorBrush(Windows::UI::Color{ 255, 231, 76, 60 })); // Vibrant matching text
                    EditStatusText().Text(L"Error: Failed to write metadata back.");
                }

                // Enqueue the animation to run in the next turn, ensuring layout has completed
                dispatcherQueue.TryEnqueue([this]() {
                    try
                    {
                        AnimationHelper::AnimateEntrance(EditStatusCard(), std::chrono::milliseconds(0), std::chrono::milliseconds(400));
                    }
                    catch (...) {}
                });
            });

            // Disappear automatically after 10 seconds
            co_await winrt::resume_after(std::chrono::seconds(10));
            dispatcherQueue.TryEnqueue([this, currentClickCount]() {
                // Only collapse if the user hasn't clicked it again to start a new save action
                if (m_saveClickCount == currentClickCount)
                {
                    EditStatusCard().Visibility(Visibility::Collapsed);
                }
            });
        }
        catch (...)
        {
            dispatcherQueue.TryEnqueue([this]() {
                EditSaveButton().IsEnabled(true);
                EditSaveButton().Content(box_value(L"Save Changes"));
            });
        }
        co_return;
    }

    
    // TAB 3: Remove All Metadata (Nuclear Scrub)
    
    void MetadataPage::OnRemovePickClick(IInspectable const&, RoutedEventArgs const&)
    {
        OnRemovePickClickAsync();
    }

    winrt::fire_and_forget MetadataPage::OnRemovePickClickAsync()
    {
        // Cache the DispatcherQueue on the UI thread before background thread switching
        auto dispatcherQueue = this->DispatcherQueue();

        try
        {
            HWND hwnd = GetWindowHandle();
            winrt::Microsoft::UI::WindowId windowId = winrt::Microsoft::UI::GetWindowIdFromWindow(hwnd);
            
            FileOpenPicker picker(windowId);
            picker.SuggestedStartLocation(PickerLocationId::ComputerFolder);
            picker.FileTypeFilter().Append(L"*");

            auto results = co_await picker.PickMultipleFilesAsync();
            if (results && results.Size() > 0)
            {
                std::vector<winrt::MetaScrub::FileItem> tempItems;
                std::vector<StorageFile> tempFiles;

                for (uint32_t i = 0; i < results.Size(); i++)
                {
                    PickFileResult res = results.GetAt(i);
                    hstring path = res.Path();
                    
                    StorageFile file = co_await StorageFile::GetFileFromPathAsync(path);
                    auto properties = co_await file.GetBasicPropertiesAsync();

                    auto item = winrt::make<FileItem>();
                    item.Name(file.Name());
                    item.Path(file.Path());
                    item.Size(hstring(FormatFileSize(properties.Size())));
                    item.FileObj(file);

                    tempItems.push_back(item);
                    tempFiles.push_back(file);
                }

                dispatcherQueue.TryEnqueue([this, tempItems, tempFiles, dispatcherQueue]() {
                    RemovePlaceholder().Visibility(Visibility::Collapsed);
                    RemoveClearButton().IsEnabled(true);
                    RemoveScrubButton().IsEnabled(true);

                    for (const auto& item : tempItems)
                    {
                        m_removeFilesList.Append(item);
                    }
                    
                    m_filesToScrub.insert(m_filesToScrub.end(), tempFiles.begin(), tempFiles.end());

                    // Enqueue the animation to run in the next turn, ensuring layout has completed
                    dispatcherQueue.TryEnqueue([this]() {
                        try
                        {
                            AnimationHelper::AnimateEntrance(RemoveListView(), std::chrono::milliseconds(0), std::chrono::milliseconds(400));
                        }
                        catch (...) {}
                    });
                });
            }
        }
        catch (...) {}
    }

    void MetadataPage::OnRemoveClearClick(IInspectable const&, RoutedEventArgs const&)
    {
        m_removeFilesList.Clear();
        m_filesToScrub.clear();
        RemoveClearButton().IsEnabled(false);
        RemoveScrubButton().IsEnabled(false);
        RemovePlaceholder().Visibility(Visibility::Visible);
        RemoveReportCard().Visibility(Visibility::Collapsed);
        RemoveNoReportCard().Visibility(Visibility::Visible);
    }

    void MetadataPage::OnRemoveScrubClick(IInspectable const&, RoutedEventArgs const&)
    {
        OnRemoveScrubClickAsync();
    }

    winrt::fire_and_forget MetadataPage::OnRemoveScrubClickAsync()
    {
        // Cache the DispatcherQueue and weak ref on the UI thread before background thread switching
        auto dispatcherQueue = this->DispatcherQueue();
        auto weakThis = this->get_weak();

        if (m_filesToScrub.empty())
        {
            co_return;
        }

        // 1. Double confirm with ContentDialog
        ContentDialog dialog;
        dialog.XamlRoot(this->XamlRoot());
        dialog.Title(box_value(L"Confirm Nuclear Scrub"));
        dialog.Content(box_value(L"This will wipe all EXIF, XMP, IPTC, Audio ID3 tags, Alternate Data Streams (ADS) and Windows Property Store keys from all chosen files.\n\nAre you sure you want to proceed?"));
        dialog.PrimaryButtonText(L"Wipe Everything");
        dialog.CloseButtonText(L"Cancel");
        dialog.DefaultButton(ContentDialogButton::Close);

        ContentDialogResult result = co_await dialog.ShowAsync();
        if (result != ContentDialogResult::Primary)
        {
            co_return;
        }

        // 2. Perform scrub on a background thread
        RemoveScrubButton().IsEnabled(false);
        RemoveScrubButton().Content(box_value(L"Scrubbing..."));

        uint32_t successCount = 0;
        uint32_t failCount = 0;

        std::vector<std::wstring> filePaths;
        filePaths.reserve(m_filesToScrub.size());
        for (const auto& f : m_filesToScrub)
        {
            filePaths.push_back(f.Path().c_str());
        }

        co_await winrt::resume_background();

        for (const auto& path : filePaths)
        {
            if (MetadataHelper::StripAllMetadata(path))
            {
                successCount++;
            }
            else
            {
                failCount++;
            }
        }

        // 3. Update UI
        dispatcherQueue.TryEnqueue([weakThis, successCount, failCount, filePaths, dispatcherQueue]() {
            auto strongThis = weakThis.get();
            if (!strongThis) return;

            strongThis->RemoveScrubButton().IsEnabled(!strongThis->m_filesToScrub.empty());
            strongThis->RemoveScrubButton().Content(box_value(L"Scrub Metadata Now"));

            strongThis->RemoveNoReportCard().Visibility(Visibility::Collapsed);
            strongThis->RemoveReportCard().Visibility(Visibility::Visible);

            strongThis->RemoveSuccessCount().Text(winrt::to_hstring(successCount));
            strongThis->RemoveFailCount().Text(winrt::to_hstring(failCount));

            // Refresh View/Edit tabs if their currently loaded file was scrubbed
            for (size_t i = 0; i < filePaths.size() && i < strongThis->m_filesToScrub.size(); ++i)
            {
                if (!strongThis->m_viewLoadedPath.empty() && filePaths[i] == strongThis->m_viewLoadedPath)
                {
                    strongThis->LoadFileMetadataForView(strongThis->m_filesToScrub[i]);
                }
                if (!strongThis->m_editLoadedPath.empty() && filePaths[i] == strongThis->m_editLoadedPath)
                {
                    strongThis->LoadFileMetadataForEdit(strongThis->m_filesToScrub[i]);
                }
            }

            // Enqueue the animation to run in the next turn, ensuring layout has completed
            dispatcherQueue.TryEnqueue([weakThis]() {
                try
                {
                    if (auto strong = weakThis.get())
                    {
                        AnimationHelper::AnimateEntrance(strong->RemoveReportCard(), std::chrono::milliseconds(0), std::chrono::milliseconds(400));
                    }
                }
                catch (...) {}
            });
        });
    }

    winrt::fire_and_forget MetadataPage::LoadFileMetadataForView(StorageFile file)
    {
        auto dispatcherQueue = this->DispatcherQueue();
        try
        {
            if (file)
            {
                hstring path = file.Path();
                m_viewLoadedPath = path.c_str();

                auto properties = co_await file.GetBasicPropertiesAsync();

                // Call helper to read all metadata
                std::vector<MetadataHelper::TagEntry> tags = MetadataHelper::ReadAllMetadata(m_viewLoadedPath);

                std::vector<IInspectable> winrtEntries;
                for (const auto& tag : tags)
                {
                    auto entry = winrt::make<MetadataEntry>();
                    entry.Category(tag.category.c_str());
                    entry.Key(tag.key.c_str());
                    entry.Value(tag.value.c_str());
                    entry.IsEditable(tag.editable);
                    winrtEntries.push_back(entry);
                }

                // UI Dispatching
                dispatcherQueue.TryEnqueue([this, file, properties, winrtEntries]() {
                    ViewPlaceholder().Visibility(Visibility::Collapsed);
                    ViewNoFileCard().Visibility(Visibility::Collapsed);
                    ViewInfoCard().Visibility(Visibility::Visible);

                    ViewFileName().Text(file.Name());
                    ViewFilePath().Text(file.Path());
                    ViewFileSize().Text(hstring(FormatFileSize(properties.Size())));

                    // Clear and load items
                    m_viewMetadataList.Clear();
                    for (const auto& item : winrtEntries)
                    {
                        m_viewMetadataList.Append(item);
                    }

                    // Animate the ListView entrance
                    AnimationHelper::AnimateEntrance(ViewMetadataListView(), std::chrono::milliseconds(0), std::chrono::milliseconds(500));
                });
            }
        }
        catch (...) {}
    }

    winrt::fire_and_forget MetadataPage::LoadFileMetadataForEdit(StorageFile file)
    {
        auto dispatcherQueue = this->DispatcherQueue();
        try
        {
            if (file)
            {
                hstring path = file.Path();
                m_editLoadedPath = path.c_str();
                m_saveClickCount = 0; 

                // Read tags to populate edit boxes
                std::vector<MetadataHelper::TagEntry> tags = MetadataHelper::ReadAllMetadata(m_editLoadedPath);

                std::wstring title, author, album, genre, subject, keywords, comments;

                for (const auto& tag : tags)
                {
                    if (tag.key == L"Title") title = tag.value;
                    else if (tag.key == L"Author" || tag.key == L"Artist") author = tag.value;
                    else if (tag.key == L"Album") album = tag.value;
                    else if (tag.key == L"Genre") genre = tag.value;
                    else if (tag.key == L"Subject") subject = tag.value;
                    else if (tag.key == L"Keywords") keywords = tag.value;
                    else if (tag.key == L"Comment" || tag.key == L"Comments") comments = tag.value;
                }

                auto properties = co_await file.GetBasicPropertiesAsync();

                dispatcherQueue.TryEnqueue([this, file, properties, title, author, album, genre, subject, keywords, comments]() {
                    EditPlaceholder().Visibility(Visibility::Collapsed);
                    EditFieldsScrollViewer().Visibility(Visibility::Visible);
                    EditSaveButton().IsEnabled(true);

                    EditFileName().Text(file.Name());
                    EditFilePath().Text(file.Path());
                    EditFileSize().Text(hstring(FormatFileSize(properties.Size())));
                    EditInfoCard().Visibility(Visibility::Visible);

                    EditTitleBox().Text(title.c_str());
                    EditAuthorBox().Text(author.c_str());
                    EditAlbumBox().Text(album.c_str());
                    EditGenreBox().Text(genre.c_str());
                    EditSubjectBox().Text(subject.c_str());
                    EditKeywordsBox().Text(keywords.c_str());
                    EditCommentsBox().Text(comments.c_str());

                    EditStatusCard().Visibility(Visibility::Collapsed);

                    AnimationHelper::AnimateEntrance(EditFieldsScrollViewer(), std::chrono::milliseconds(0), std::chrono::milliseconds(400));
                });
            }
        }
        catch (...) {}
        co_return;
    }

    winrt::fire_and_forget MetadataPage::InitializeFromGlobalSelection()
    {
        auto dispatcherQueue = this->DispatcherQueue();
        try
        {
            auto selectedFiles = winrt::MetaScrub::implementation::App::GetSelectedFiles();
            if (selectedFiles.empty())
            {
                co_return;
            }

            // 1. Load first file for View and Edit metadata tabs
            StorageFile firstFile = selectedFiles[0];
            LoadFileMetadataForView(firstFile);
            LoadFileMetadataForEdit(firstFile);

            // 2. Populate all selected files into Tab 3 (Remove All Metadata)
            std::vector<winrt::MetaScrub::FileItem> tempItems;
            std::vector<StorageFile> tempFiles;

            for (const auto& file : selectedFiles)
            {
                auto properties = co_await file.GetBasicPropertiesAsync();

                auto item = winrt::make<FileItem>();
                item.Name(file.Name());
                item.Path(file.Path());
                item.Size(hstring(FormatFileSize(properties.Size())));
                item.FileObj(file);

                tempItems.push_back(item);
                tempFiles.push_back(file);
            }

            // Marshal to UI thread
            dispatcherQueue.TryEnqueue([this, tempItems, tempFiles]() {
                RemovePlaceholder().Visibility(Visibility::Collapsed);
                RemoveClearButton().IsEnabled(true);
                RemoveScrubButton().IsEnabled(true);

                m_removeFilesList.Clear();
                for (const auto& item : tempItems)
                {
                    m_removeFilesList.Append(item);
                }

                m_filesToScrub = tempFiles;

                AnimationHelper::AnimateEntrance(RemoveListView(), std::chrono::milliseconds(0), std::chrono::milliseconds(400));
            });
        }
        catch (...) {}
    }
}
