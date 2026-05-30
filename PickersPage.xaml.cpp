#include "pch.h"
#include "PickersPage.xaml.h"
#include "AnimationHelper.h"

#include "PickersPage.xaml.g.h"

#include <sstream>
#include <fstream>
#include <iomanip>
#include <algorithm>

#include <winrt/Windows.Globalization.DateTimeFormatting.h>
#include <winrt/Microsoft.UI.h>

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
    static void LogDebug(const std::wstring& msg);
}

namespace winrt::MetaScrub::implementation
{
    static winrt::Microsoft::UI::Xaml::Media::Geometry parseGeometry(std::wstring_view figures) {
        std::wstring xaml = L"<PathGeometry xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' Figures='" + std::wstring(figures) + L"' />";
        return winrt::Microsoft::UI::Xaml::Markup::XamlReader::Load(xaml).as<winrt::Microsoft::UI::Xaml::Media::Geometry>();
    }

    template <typename D, typename... I>
    void PickersPageT<D, I...>::InitializeComponent()
    {
        if (!_contentLoaded)
        {
            _contentLoaded = true;
            ::winrt::Windows::Foundation::Uri resourceLocator{ L"ms-appx:///PickersPage.xaml" };
            ::winrt::Microsoft::UI::Xaml::Application::LoadComponent(*this, resourceLocator);
            
            if (auto root = this->Content().try_as<::winrt::Microsoft::UI::Xaml::FrameworkElement>())
            {
                _PickersPivot = root.FindName(L"PickersPivot").try_as<::winrt::Microsoft::UI::Xaml::Controls::Pivot>();
                
                // Tab 1 Elements
                _SingleFilterComboBox = root.FindName(L"SingleFilterComboBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::ComboBox>();
                _SinglePickerButton = root.FindName(L"SinglePickerButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _SinglePropertiesCard = root.FindName(L"SinglePropertiesCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
                _SingleFileName = root.FindName(L"SingleFileName").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _SingleFilePath = root.FindName(L"SingleFilePath").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _SingleFileSize = root.FindName(L"SingleFileSize").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _SingleFileDate = root.FindName(L"SingleFileDate").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _SingleFileType = root.FindName(L"SingleFileType").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _SingleNoFileCard = root.FindName(L"SingleNoFileCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
                _SinglePreviewScrollViewer = root.FindName(L"SinglePreviewScrollViewer").try_as<::winrt::Microsoft::UI::Xaml::Controls::ScrollViewer>();
                _SinglePreviewTextBox = root.FindName(L"SinglePreviewTextBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _SingleImagePreviewContainer = root.FindName(L"SingleImagePreviewContainer").try_as<::winrt::Microsoft::UI::Xaml::Controls::Grid>();
                _SingleImageProperties = root.FindName(L"SingleImageProperties").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _SinglePlaceholderPreview = root.FindName(L"SinglePlaceholderPreview").try_as<::winrt::Microsoft::UI::Xaml::Controls::Grid>();
                
                // Tab 2 Elements
                _MultiPickerButton = root.FindName(L"MultiPickerButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _MultiClearButton = root.FindName(L"MultiClearButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _MultiListView = root.FindName(L"MultiListView").try_as<::winrt::Microsoft::UI::Xaml::Controls::ListView>();
                _MultiPlaceholderText = root.FindName(L"MultiPlaceholderText").try_as<::winrt::Microsoft::UI::Xaml::Controls::Grid>();
                _MultiDetailsCard = root.FindName(L"MultiDetailsCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
                _MultiSelName = root.FindName(L"MultiSelName").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _MultiSelPath = root.FindName(L"MultiSelPath").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _MultiSelSize = root.FindName(L"MultiSelSize").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _MultiSelDate = root.FindName(L"MultiSelDate").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _MultiNoSelectionCard = root.FindName(L"MultiNoSelectionCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
                _MultiTotalCount = root.FindName(L"MultiTotalCount").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _MultiTotalSize = root.FindName(L"MultiTotalSize").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                
                // Tab 3 Elements
                _FolderPickerButton = root.FindName(L"FolderPickerButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _FolderPathTextBlock = root.FindName(L"FolderPathTextBlock").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _FolderSearchTextBox = root.FindName(L"FolderSearchTextBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _FolderSortComboBox = root.FindName(L"FolderSortComboBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::ComboBox>();
                _FolderListView = root.FindName(L"FolderListView").try_as<::winrt::Microsoft::UI::Xaml::Controls::ListView>();
                _FolderPlaceholderText = root.FindName(L"FolderPlaceholderText").try_as<::winrt::Microsoft::UI::Xaml::Controls::Grid>();
                
                // Tab 4 Elements
                _SaveContentTextBox = root.FindName(L"SaveContentTextBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _SaveTypeComboBox = root.FindName(L"SaveTypeComboBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::ComboBox>();
                _SaveFileNameTextBox = root.FindName(L"SaveFileNameTextBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBox>();
                _SaveFileButton = root.FindName(L"SaveFileButton").try_as<::winrt::Microsoft::UI::Xaml::Controls::Button>();
                _SaveDiagnosticCard = root.FindName(L"SaveDiagnosticCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
                _SaveDiagnosticIcon = root.FindName(L"SaveDiagnosticIcon").try_as<::winrt::Microsoft::UI::Xaml::Controls::PathIcon>();
                _SaveDiagnosticTitle = root.FindName(L"SaveDiagnosticTitle").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _SaveDiagnosticMessage = root.FindName(L"SaveDiagnosticMessage").try_as<::winrt::Microsoft::UI::Xaml::Controls::TextBlock>();
                _SaveNoDiagnosticCard = root.FindName(L"SaveNoDiagnosticCard").try_as<::winrt::Microsoft::UI::Xaml::Controls::Border>();
            }
        }
    }

    template <typename D, typename... I>
    void PickersPageT<D, I...>::Connect(int32_t, IInspectable const&)
    {
        _contentLoaded = true;
    }

    template <typename D, typename... I>
    ::winrt::Microsoft::UI::Xaml::Markup::IComponentConnector PickersPageT<D, I...>::GetBindingConnector(int32_t, IInspectable const&)
    {
        return nullptr;
    }

    template <typename D, typename... I>
    void PickersPageT<D, I...>::UnloadObject(::winrt::Microsoft::UI::Xaml::DependencyObject const&)
    {
    }

    template <typename D, typename... I>
    void PickersPageT<D, I...>::DisconnectUnloadedObject(int32_t)
    {
    }

    template struct PickersPageT<struct PickersPage>;
}

namespace winrt::MetaScrub::implementation
{
    PickersPage::PickersPage() :
        m_multiFilesList(winrt::single_threaded_observable_vector<IInspectable>()),
        m_folderItemsList(winrt::single_threaded_observable_vector<IInspectable>())
    {
        LogDebug(L"[DEBUG] PickersPage constructor started");
        try
        {
            InitializeComponent();
            LogDebug(L"[DEBUG] PickersPage InitializeComponent completed");
        }
        catch (winrt::hresult_error const& ex)
        {
            LogDebug(L"[ERROR] PickersPage InitializeComponent crashed: " + std::wstring(ex.message().c_str()));
            throw;
        }

        if (auto multiListView = MultiListView())
        {
            multiListView.ItemsSource(m_multiFilesList);
            multiListView.SelectionChanged([this](auto const& sender, auto const& e) { OnMultiSelectionChanged(sender, e); });
        }
        if (auto folderListView = FolderListView())
        {
            folderListView.ItemsSource(m_folderItemsList);
        }

        // Connect event handlers
        if (auto singlePickerButton = SinglePickerButton())
        {
            singlePickerButton.Click([this](auto const& sender, auto const& e) { OnSinglePickerClick(sender, e); });
        }
        if (auto multiPickerButton = MultiPickerButton())
        {
            multiPickerButton.Click([this](auto const& sender, auto const& e) { OnMultiPickerClick(sender, e); });
        }
        if (auto multiClearButton = MultiClearButton())
        {
            multiClearButton.Click([this](auto const& sender, auto const& e) { OnMultiClearClick(sender, e); });
        }
        if (auto folderPickerButton = FolderPickerButton())
        {
            folderPickerButton.Click([this](auto const& sender, auto const& e) { OnFolderPickerClick(sender, e); });
        }
        if (auto folderSearchTextBox = FolderSearchTextBox())
        {
            folderSearchTextBox.TextChanged([this](auto const& sender, auto const& e) { OnFolderSearchTextChanged(sender, e); });
        }
        if (auto folderSortComboBox = FolderSortComboBox())
        {
            folderSortComboBox.SelectionChanged([this](auto const& sender, auto const& e) { OnFolderSortChanged(sender, e); });
        }
        if (auto saveTypeComboBox = SaveTypeComboBox())
        {
            saveTypeComboBox.SelectionChanged([this](auto const& sender, auto const& e) { OnSaveTypeChanged(sender, e); });
        }
        if (auto saveFileButton = SaveFileButton())
        {
            saveFileButton.Click([this](auto const& sender, auto const& e) { OnSaveFileClick(sender, e); });
        }

        // Hover Animations for primary buttons
        if (auto singlePickerButton = SinglePickerButton())
        {
            singlePickerButton.PointerEntered([this](auto const&, auto const&) {
                AnimationHelper::AnimateScalePop(SinglePickerButton());
            });
        }
        if (auto multiPickerButton = MultiPickerButton())
        {
            multiPickerButton.PointerEntered([this](auto const&, auto const&) {
                AnimationHelper::AnimateScalePop(MultiPickerButton());
            });
        }
        if (auto folderPickerButton = FolderPickerButton())
        {
            folderPickerButton.PointerEntered([this](auto const&, auto const&) {
                AnimationHelper::AnimateScalePop(FolderPickerButton());
            });
        }
        if (auto saveFileButton = SaveFileButton())
        {
            saveFileButton.PointerEntered([this](auto const&, auto const&) {
                AnimationHelper::AnimateScalePop(SaveFileButton());
            });
        }

        LogDebug(L"[DEBUG] PickersPage constructor finished");
    }

    HWND PickersPage::GetWindowHandle()
    {
        // 1. Primary: check our cached main window HWND from App activation
        if (HWND hwnd = winrt::MetaScrub::implementation::App::GetMainWindowHwnd())
        {
            return hwnd;
        }

        // 2. Secondary: try active window
        if (HWND hwnd = ::GetActiveWindow())
        {
            return hwnd;
        }

        // 3. Fallback: find the first visible top-level window belonging to this process
        struct FindCtx { DWORD pid; HWND result; };
        FindCtx ctx{ ::GetCurrentProcessId(), nullptr };
        ::EnumWindows([](HWND w, LPARAM lp) -> BOOL {
            auto& c = *reinterpret_cast<FindCtx*>(lp);
            DWORD wPid = 0;
            ::GetWindowThreadProcessId(w, &wPid);
            if (wPid == c.pid && ::IsWindowVisible(w))
            {
                c.result = w;
                return FALSE; 
            }
            return TRUE;
        }, reinterpret_cast<LPARAM>(&ctx));

        if (ctx.result)
        {
            return ctx.result;
        }

        return ::GetForegroundWindow();
    }

    std::wstring PickersPage::FormatFileSize(uintmax_t bytes)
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

    static void LogDebug(const std::wstring& msg)
    {
        WriteLogDirect(msg);
    }

    //  Tab 1: Single File Picker (Using Modern WASDK 2.1.x Pickers)
    
    void PickersPage::OnSinglePickerClick(
        [[maybe_unused]] IInspectable const& sender, 
        [[maybe_unused]] RoutedEventArgs const& e)
    {
        LogDebug(L"--- OnSinglePickerClick ---");
        OnSinglePickerClickAsync();
    }

    winrt::fire_and_forget PickersPage::OnSinglePickerClickAsync()
    {
        auto dispatcherQueue = this->DispatcherQueue();
        try
        {
            LogDebug(L"--- OnSinglePickerClick ---");
            HWND hwnd = GetWindowHandle();
            std::wstringstream ss;
            ss << L"HWND value: 0x" << std::hex << reinterpret_cast<uintptr_t>(hwnd);
            LogDebug(ss.str());

            winrt::Microsoft::UI::WindowId windowId = winrt::Microsoft::UI::GetWindowIdFromWindow(hwnd);
            ss.str(L"");
            ss.clear();
            ss << L"WindowId value: " << windowId.Value;
            LogDebug(ss.str());

            LogDebug(L"Instantiating modern WASDK FileOpenPicker...");
            FileOpenPicker picker(windowId);
            LogDebug(L"FileOpenPicker successfully instantiated");
            
            picker.SuggestedStartLocation(PickerLocationId::ComputerFolder);

            // Configure file filter based on ComboBox selection
            int filterIndex = SingleFilterComboBox().SelectedIndex();
            if (filterIndex == 0) // All Files
            {
                picker.FileTypeFilter().Append(L"*");
            }
            else if (filterIndex == 1) // Text
            {
                picker.FileTypeFilter().Append(L".txt");
                picker.FileTypeFilter().Append(L".log");
                picker.FileTypeFilter().Append(L".md");
            }
            else if (filterIndex == 2) // Images
            {
                picker.FileTypeFilter().Append(L".png");
                picker.FileTypeFilter().Append(L".jpg");
                picker.FileTypeFilter().Append(L".jpeg");
                picker.FileTypeFilter().Append(L".gif");
            }
            else if (filterIndex == 3) // Media
            {
                picker.FileTypeFilter().Append(L".mp3");
                picker.FileTypeFilter().Append(L".mp4");
                picker.FileTypeFilter().Append(L".wav");
            }

            LogDebug(L"Showing FileOpenPicker dialog...");
            PickFileResult result = co_await picker.PickSingleFileAsync();
            LogDebug(L"FileOpenPicker dialog closed");
            if (result)
            {
                hstring path = result.Path();
                
                // Retrieve traditional StorageFile from modern string-based path to access rich diagnostics
                StorageFile file = co_await StorageFile::GetFileFromPathAsync(path);
                winrt::MetaScrub::implementation::App::ClearSelectedFiles();
                winrt::MetaScrub::implementation::App::AddSelectedFile(file);
                
                auto properties = co_await file.GetBasicPropertiesAsync();
                
                hstring ext = file.FileType();
                std::wstring extLower = ext.c_str();
                std::transform(extLower.begin(), extLower.end(), extLower.begin(), ::tolower);

                std::wstring imageDimensionsInfo;
                bool isImage = (extLower == L".png" || extLower == L".jpg" || extLower == L".jpeg" || extLower == L".gif");
                if (isImage)
                {
                    try
                    {
                        auto imgProps = co_await file.Properties().GetImagePropertiesAsync();
                        std::wstringstream ss2;
                        ss2 << L"Image Dimensions: " << imgProps.Width() << L" x " << imgProps.Height();
                        if (!imgProps.Title().empty())
                        {
                            ss2 << L"\nTitle: " << imgProps.Title().c_str();
                        }
                        imageDimensionsInfo = ss2.str();
                    }
                    catch (...)
                    {
                        imageDimensionsInfo = L"Image details loaded (metadata reading failed).";
                    }
                }

                // Dispatch back to UI thread using TryEnqueue
                dispatcherQueue.TryEnqueue([this, file, properties, extLower, isImage, imageDimensionsInfo]() {
                    
                    SinglePlaceholderPreview().Visibility(Visibility::Collapsed);
                    SingleNoFileCard().Visibility(Visibility::Collapsed);
                    SinglePropertiesCard().Visibility(Visibility::Visible);

                    SingleFileName().Text(file.Name());
                    SingleFilePath().Text(file.Path());
                    SingleFileType().Text(file.FileType());
                    SingleFileSize().Text(hstring(FormatFileSize(properties.Size())));

                    // Localized date formatting using Windows.Globalization
                    Windows::Globalization::DateTimeFormatting::DateTimeFormatter formatter(L"longdate longtime");
                    SingleFileDate().Text(formatter.Format(properties.DateModified()));

                    if (isImage)
                    {
                        SinglePreviewScrollViewer().Visibility(Visibility::Collapsed);
                        SingleImagePreviewContainer().Visibility(Visibility::Visible);
                        SingleImageProperties().Text(hstring(imageDimensionsInfo));
                    }
                    else if (extLower == L".txt" || extLower == L".log" || extLower == L".md" || extLower == L".json" || extLower == L".csv" || file.ContentType().starts_with(L"text/"))
                    {
                        SinglePreviewScrollViewer().Visibility(Visibility::Visible);
                        SingleImagePreviewContainer().Visibility(Visibility::Collapsed);
                        
                        LoadTextPreview(file);
                    }
                    else
                    {
                        SinglePreviewScrollViewer().Visibility(Visibility::Visible);
                        SingleImagePreviewContainer().Visibility(Visibility::Collapsed);
                        
                        std::wstringstream ss2;
                        ss2 << L"[Binary Format Detect]\n"
                           << L"Selected file type (" << extLower << L") is unsupported for direct text parsing.\n\n"
                           << L"Diagnostics view is limited to metadata card properties.";
                        SinglePreviewTextBox().Text(hstring(ss2.str()));
                    }

                    // Animate properties card entrance
                    AnimationHelper::AnimateEntrance(SinglePropertiesCard(), std::chrono::milliseconds(0), std::chrono::milliseconds(450));
                });
            }
        }
        catch (winrt::hresult_error const& ex)
        {
            LogDebug(L"OnSinglePickerClick crashed with exception: " + std::wstring(ex.message().c_str()));
            
            dispatcherQueue.TryEnqueue([this, msg = ex.message()]() {
                SinglePreviewScrollViewer().Visibility(Visibility::Visible);
                SinglePreviewTextBox().Text(L"Error picking file: " + msg);
            });
        }
    }

    winrt::Windows::Foundation::IAsyncAction PickersPage::LoadTextPreview(StorageFile file)
    {
        auto dispatcherQueue = this->DispatcherQueue();
        try
        {
            // Read first 2KB of text to prevent loading massive files into memory
            auto buffer = co_await FileIO::ReadTextAsync(file);
            hstring content = buffer;
            std::wstring resultString;
            if (content.size() > 2000)
            {
                resultString = std::wstring(content.c_str(), 2000);
                resultString += L"\n\n... [Content truncated for preview. Total size: " + std::to_wstring(content.size()) + L" chars] ...";
            }
            else
            {
                resultString = content.c_str();
            }

            // Marshal to UI thread!
            dispatcherQueue.TryEnqueue([this, resultString]() {
                SinglePreviewTextBox().Text(hstring(resultString));
            });
        }
        catch (...)
        {
            dispatcherQueue.TryEnqueue([this]() {
                SinglePreviewTextBox().Text(L"Failed to read file text content. The file might contain binary data or is currently locked by another process.");
            });
        }
    }

    //  Tab 2: Multiple Files Picker (Using Modern WASDK 2.1.x Pickers)
   
    void PickersPage::OnMultiPickerClick(
        [[maybe_unused]] IInspectable const& sender, 
        [[maybe_unused]] RoutedEventArgs const& e)
    {
        LogDebug(L"--- OnMultiPickerClick ---");
        OnMultiPickerClickAsync();
    }

    winrt::fire_and_forget PickersPage::OnMultiPickerClickAsync()
    {
        auto dispatcherQueue = this->DispatcherQueue();
        try
        {
            LogDebug(L"--- OnMultiPickerClick ---");
            HWND hwnd = GetWindowHandle();
            winrt::Microsoft::UI::WindowId windowId = winrt::Microsoft::UI::GetWindowIdFromWindow(hwnd);
            
            LogDebug(L"Instantiating modern WASDK FileOpenPicker (multi)...");
            FileOpenPicker picker(windowId);
            LogDebug(L"FileOpenPicker (multi) successfully initialized");

            picker.SuggestedStartLocation(PickerLocationId::ComputerFolder);
            picker.FileTypeFilter().Append(L"*");

            LogDebug(L"Showing FileOpenPicker (multi) dialog...");
            auto results = co_await picker.PickMultipleFilesAsync();
            LogDebug(L"FileOpenPicker (multi) dialog closed");
            if (results && results.Size() > 0)
            {
                winrt::MetaScrub::implementation::App::ClearSelectedFiles();
                // Gather file items in background thread
                std::vector<winrt::MetaScrub::FileItem> tempItems;

                for (uint32_t i = 0; i < results.Size(); i++)
                {
                    PickFileResult res = results.GetAt(i);
                    hstring path = res.Path();
                    
                    StorageFile file = co_await StorageFile::GetFileFromPathAsync(path);
                    winrt::MetaScrub::implementation::App::AddSelectedFile(file);
                    auto properties = co_await file.GetBasicPropertiesAsync();

                    auto item = winrt::make<FileItem>();
                    item.Name(file.Name());
                    item.Path(file.Path());
                    item.Size(hstring(FormatFileSize(properties.Size())));
                    item.FileObj(file);

                    tempItems.push_back(item);
                }

                // Switch back to UI thread for all UI operations
                dispatcherQueue.TryEnqueue([this, tempItems, dispatcherQueue]() {
                    MultiPlaceholderText().Visibility(Visibility::Collapsed);
                    MultiClearButton().IsEnabled(true);

                    for (auto const& item : tempItems)
                    {
                        m_multiFilesList.Append(item);
                    }

                    AnimationHelper::AnimateEntrance(MultiListView(), std::chrono::milliseconds(0), std::chrono::milliseconds(450));

                    // Delegate aggregate calculations to a background task so we don't block the UI thread
                    [dispatcherQueue](auto pagePtr) -> winrt::fire_and_forget {
                        auto list = pagePtr->m_multiFilesList;
                        uint32_t count = list.Size();
                        uintmax_t totalBytes = 0;
                        
                        for (uint32_t i = 0; i < count; i++)
                        {
                            auto currentItem = list.GetAt(i).try_as<MetaScrub::FileItem>();
                            if (currentItem)
                            {
                                try
                                {
                                    auto fileObj = currentItem.FileObj();
                                    auto props = co_await fileObj.GetBasicPropertiesAsync();
                                    totalBytes += props.Size();
                                }
                                catch (...) {}
                            }
                        }
                        
                        // Switch back to UI thread using TryEnqueue
                        dispatcherQueue.TryEnqueue([pagePtr, count, totalBytes]() {
                            pagePtr->MultiTotalCount().Text(winrt::to_hstring(count));
                            pagePtr->MultiTotalSize().Text(pagePtr->FormatFileSize(totalBytes));
                        });
                    }(this);
                });
            }
        }
        catch (winrt::hresult_error const& ex)
        {
            LogDebug(L"OnMultiPickerClick crashed with exception: " + std::wstring(ex.message().c_str()));
        }
    }

    void PickersPage::OnMultiClearClick(
        [[maybe_unused]] IInspectable const& sender, 
        [[maybe_unused]] RoutedEventArgs const& e)
    {
        m_multiFilesList.Clear();
        winrt::MetaScrub::implementation::App::ClearSelectedFiles();
        MultiClearButton().IsEnabled(false);
        MultiPlaceholderText().Visibility(Visibility::Visible);

        MultiDetailsCard().Visibility(Visibility::Collapsed);
        MultiNoSelectionCard().Visibility(Visibility::Visible);

        MultiTotalCount().Text(L"0");
        MultiTotalSize().Text(L"0 B");
    }

    void PickersPage::OnMultiSelectionChanged(
        [[maybe_unused]] IInspectable const& sender, 
        [[maybe_unused]] SelectionChangedEventArgs const& e)
    {
        auto selected = MultiListView().SelectedItem();
        if (!selected)
        {
            MultiDetailsCard().Visibility(Visibility::Collapsed);
            MultiNoSelectionCard().Visibility(Visibility::Visible);
            return;
        }

        auto item = selected.try_as<MetaScrub::FileItem>();
        if (item)
        {
            MultiDetailsCard().Visibility(Visibility::Visible);
            MultiNoSelectionCard().Visibility(Visibility::Collapsed);

            MultiSelName().Text(item.Name());
            MultiSelPath().Text(item.Path());
            MultiSelSize().Text(item.Size());

            auto dispatcherQueue = this->DispatcherQueue();
            // Run the async retrieval of properties using a fire-and-forget lambda
            [dispatcherQueue](auto pagePtr, auto fileObj) -> winrt::fire_and_forget {
                try
                {
                    auto props = co_await fileObj.GetBasicPropertiesAsync();
                    Windows::Globalization::DateTimeFormatting::DateTimeFormatter formatter(L"longdate longtime");
                    hstring dateStr = formatter.Format(props.DateModified());

                    // Switch back to UI thread before writing to UI
                    dispatcherQueue.TryEnqueue([pagePtr, dateStr]() {
                        pagePtr->MultiSelDate().Text(dateStr);
                    });
                }
                catch (...)
                {
                    dispatcherQueue.TryEnqueue([pagePtr]() {
                        pagePtr->MultiSelDate().Text(L"Unavailable");
                    });
                }
            }(this, item.FileObj());
        }
    }

    //  Tab 3: Folder Picker & Local Explorer (Using Modern WASDK 2.1.x Pickers)
    
    void PickersPage::OnFolderPickerClick(
        [[maybe_unused]] IInspectable const& sender, 
        [[maybe_unused]] RoutedEventArgs const& e)
    {
        LogDebug(L"--- OnFolderPickerClick ---");
        OnFolderPickerClickAsync();
    }

    winrt::fire_and_forget PickersPage::OnFolderPickerClickAsync()
    {
        auto dispatcherQueue = this->DispatcherQueue();
        try
        {
            LogDebug(L"--- OnFolderPickerClick ---");
            HWND hwnd = GetWindowHandle();
            winrt::Microsoft::UI::WindowId windowId = winrt::Microsoft::UI::GetWindowIdFromWindow(hwnd);
            
            LogDebug(L"Instantiating modern WASDK FolderPicker...");
            FolderPicker picker(windowId);
            LogDebug(L"FolderPicker successfully initialized");

            picker.SuggestedStartLocation(PickerLocationId::Desktop);

            LogDebug(L"Showing FolderPicker dialog...");
            PickFolderResult result = co_await picker.PickSingleFolderAsync();
            LogDebug(L"FolderPicker dialog closed");
            if (result)
            {
                hstring path = result.Path();
                StorageFolder folder = co_await StorageFolder::GetFolderFromPathAsync(path);
                winrt::MetaScrub::implementation::App::ClearSelectedFiles();

                // Run heavy filesystem queries in background thread
                std::vector<winrt::MetaScrub::ExplorerItem> tempItems;

                // Retrieve all Subfolders
                auto subfolders = co_await folder.GetFoldersAsync();
                for (uint32_t i = 0; i < subfolders.Size(); ++i)
                {
                    StorageFolder sub = subfolders.GetAt(i);
                    auto properties = co_await sub.GetBasicPropertiesAsync();
                    Windows::Globalization::DateTimeFormatting::DateTimeFormatter formatter(L"longdate longtime");

                    auto exp = winrt::make<ExplorerItem>();
                    exp.Name(sub.Name());
                    exp.Path(sub.Path());
                    exp.IsFolder(true);
                    exp.SizeString(L"Folder");
                    exp.DateString(formatter.Format(properties.DateModified()));
                    exp.IconGlyph(L"\uE8B7");
                    exp.IconData(L"M20 6h-8l-2-2H4c-1.1 0-1.99.9-1.99 2L2 18c0 1.1.9 2 2 2h16c1.1 0 2-.9 2-2V8c0-1.1-.9-2-2-2z");
                    exp.IconColor(SolidColorBrush(Windows::UI::Color{ 255, 230, 180, 50 })); 
                    exp.ItemObj(sub);

                    tempItems.push_back(exp);
                }

                // Retrieve all Files
                auto files = co_await folder.GetFilesAsync();
                for (uint32_t i = 0; i < files.Size(); ++i)
                {
                    StorageFile file = files.GetAt(i);
                    winrt::MetaScrub::implementation::App::AddSelectedFile(file);
                    auto properties = co_await file.GetBasicPropertiesAsync();
                    Windows::Globalization::DateTimeFormatting::DateTimeFormatter formatter(L"longdate longtime");

                    auto exp = winrt::make<ExplorerItem>();
                    exp.Name(file.Name());
                    exp.Path(file.Path());
                    exp.IsFolder(false);
                    exp.SizeString(hstring(FormatFileSize(properties.Size())));
                    exp.DateString(formatter.Format(properties.DateModified()));
                    exp.ItemObj(file);

                    // Custom file glyphs
                    hstring ext = file.FileType();
                    std::wstring extLower = ext.c_str();
                    std::transform(extLower.begin(), extLower.end(), extLower.begin(), ::tolower);

                    if (extLower == L".png" || extLower == L".jpg" || extLower == L".jpeg" || extLower == L".gif")
                    {
                        exp.IconGlyph(L"\uEB9F"); // Photo
                        exp.IconData(L"M19 3H5c-1.1 0-2 .9-2 2v14c0 1.1.9 2 2 2h14c1.1 0 2-.9 2-2V5c0-1.1-.9-2-2-2zm0 16H5V5h14v14zm-5.04-6.71l-2.75 3.54l-1.96-2.36L6.5 17h11l-3.54-4.71z");
                        exp.IconColor(SolidColorBrush(Windows::UI::Color{ 255, 60, 170, 220 }));
                    }
                    else if (extLower == L".txt" || extLower == L".log" || extLower == L".md")
                    {
                        exp.IconGlyph(L"\uE8A5"); // Text Document
                        exp.IconData(L"M14 2H6c-1.1 0-1.99.9-1.99 2L4 20c0 1.1.89 2 1.99 2H18c1.1 0 2-.9 2-2V8l-6-6zm2 16H8v-2h8v2zm0-4H8v-2h8v2zm-3-5V3.5L18.5 9H13z");
                        exp.IconColor(SolidColorBrush(Windows::UI::Color{ 255, 120, 120, 120 }));
                    }
                    else if (extLower == L".mp3" || extLower == L".wav")
                    {
                        exp.IconGlyph(L"\uE8D6"); // Music
                        exp.IconData(L"M12 3v10.55c-.59-.34-1.27-.55-2-.55-2.21 0-4 1.79-4 4s1.79 4 4 4 4-1.79 4-4V7h4V3h-6z");
                        exp.IconColor(SolidColorBrush(Windows::UI::Color{ 255, 210, 80, 180 }));
                    }
                    else if (extLower == L".mp4")
                    {
                        exp.IconGlyph(L"\uE8B2"); // Video
                        exp.IconData(L"M17 10.5V7c0-.55-.45-1-1-1H4c-.55 0-1 .45-1 1v10c0 .55.45 1 1 1h12c.55 0 1-.45 1-1v-3.5l4 4v-11l-4 4z");
                        exp.IconColor(SolidColorBrush(Windows::UI::Color{ 255, 240, 80, 80 }));
                    }
                    else
                    {
                        exp.IconGlyph(L"\uE7C3"); // Generic File
                        exp.IconData(L"M6 2c-1.1 0-1.99.9-1.99 2L4 20c0 1.1.89 2 1.99 2H18c1.1 0 2-.9 2-2V8l-6-6H6zm7 7V3.5L18.5 9H13z");
                        exp.IconColor(SolidColorBrush(Windows::UI::Color{ 255, 80, 150, 240 }));
                    }

                    tempItems.push_back(exp);
                }

                // Switch back to UI thread for all UI operations
                dispatcherQueue.TryEnqueue([this, folder, tempItems]() {
                    m_currentFolder = folder;
                    FolderPathTextBlock().Text(folder.Path());
                    FolderPlaceholderText().Visibility(Visibility::Collapsed);
                    
                    FolderSearchTextBox().IsEnabled(true);
                    FolderSortComboBox().IsEnabled(true);
                    FolderSearchTextBox().Text(L""); // Reset search

                    m_allExplorerItems = std::move(const_cast<std::vector<winrt::MetaScrub::ExplorerItem>&>(tempItems));
                    RefreshFolderListView();
                });
            }
        }
        catch (winrt::hresult_error const& ex)
        {
            LogDebug(L"OnFolderPickerClick crashed with exception: " + std::wstring(ex.message().c_str()));
        }
    }

    void PickersPage::OnFolderSearchTextChanged(
        [[maybe_unused]] IInspectable const& sender, 
        [[maybe_unused]] TextChangedEventArgs const& e)
    {
        RefreshFolderListView();
    }

    void PickersPage::OnFolderSortChanged(
        [[maybe_unused]] IInspectable const& sender, 
        [[maybe_unused]] SelectionChangedEventArgs const& e)
    {
        RefreshFolderListView();
    }

    void PickersPage::RefreshFolderListView()
    {
        m_folderItemsList.Clear();
        if (m_allExplorerItems.empty()) return;

        std::wstring query = FolderSearchTextBox().Text().c_str();
        std::transform(query.begin(), query.end(), query.begin(), ::tolower);

        // Filter
        std::vector<winrt::MetaScrub::ExplorerItem> filtered;
        for (auto const& item : m_allExplorerItems)
        {
            std::wstring name = item.Name().c_str();
            std::transform(name.begin(), name.end(), name.begin(), ::tolower);

            if (query.empty() || name.find(query) != std::wstring::npos)
            {
                filtered.push_back(item);
            }
        }

        // Sort
        int sortIndex = FolderSortComboBox().SelectedIndex();
        std::sort(filtered.begin(), filtered.end(), [sortIndex](winrt::MetaScrub::ExplorerItem const& a, winrt::MetaScrub::ExplorerItem const& b) {
            
            // Directories always sort above files if they have identical properties
            if (a.IsFolder() != b.IsFolder())
            {
                return a.IsFolder(); // Folders go first
            }

            if (sortIndex == 0) // Name (A-Z)
            {
                return a.Name() < b.Name();
            }
            else if (sortIndex == 1) // Name (Z-A)
            {
                return a.Name() > b.Name();
            }
            else if (sortIndex == 2) // Size (Large-Small)
            {
                uintmax_t sizeA = 0;
                uintmax_t sizeB = 0;

                if (!a.IsFolder())
                {
                    try
                    {
                        auto fileA = a.ItemObj().try_as<StorageFile>();
                        auto props = fileA.GetBasicPropertiesAsync().get();
                        sizeA = props.Size();
                    }
                    catch (...) {}
                }
                if (!b.IsFolder())
                {
                    try
                    {
                        auto fileB = b.ItemObj().try_as<StorageFile>();
                        auto props = fileB.GetBasicPropertiesAsync().get();
                        sizeB = props.Size();
                    }
                    catch (...) {}
                }
                return sizeA > sizeB;
            }
            else if (sortIndex == 3) // Date (Newest-Oldest)
            {
                winrt::Windows::Foundation::DateTime dateA{}, dateB{};
                try {
                    dateA = a.ItemObj().GetBasicPropertiesAsync().get().DateModified();
                } catch (...) {}
                try {
                    dateB = b.ItemObj().GetBasicPropertiesAsync().get().DateModified();
                } catch (...) {}
                return dateA > dateB;
            }
            return false;
        });

        for (auto const& item : filtered)
        {
            m_folderItemsList.Append(item);
        }

        AnimationHelper::AnimateEntrance(FolderListView(), std::chrono::milliseconds(0), std::chrono::milliseconds(400));
    }

    //  Tab 4: Save Creator Console (Using Modern WASDK 2.1.x Pickers)
   
    void PickersPage::OnSaveTypeChanged(
        [[maybe_unused]] IInspectable const& sender, 
        [[maybe_unused]] SelectionChangedEventArgs const& e)
    {
        // Suggest automatic extension in textbox based on configuration
        int idx = SaveTypeComboBox().SelectedIndex();
        std::wstring base = SaveFileNameTextBox().Text().c_str();
        size_t dot = base.find_last_of(L'.');
        if (dot != std::wstring::npos)
        {
            base = base.substr(0, dot);
        }

        if (idx == 0) SaveFileNameTextBox().Text(hstring(base + L".txt"));
        else if (idx == 1) SaveFileNameTextBox().Text(hstring(base + L".json"));
        else if (idx == 2) SaveFileNameTextBox().Text(hstring(base + L".csv"));
        else if (idx == 3) SaveFileNameTextBox().Text(hstring(base + L".md"));
    }

    void PickersPage::OnSaveFileClick(
        [[maybe_unused]] IInspectable const& sender, 
        [[maybe_unused]] RoutedEventArgs const& e)
    {
        LogDebug(L"--- OnSaveFileClick ---");
        OnSaveFileClickAsync();
    }

    winrt::fire_and_forget PickersPage::OnSaveFileClickAsync()
    {
        auto dispatcherQueue = this->DispatcherQueue();
        try
        {
            LogDebug(L"--- OnSaveFileClick ---");
            HWND hwnd = GetWindowHandle();
            winrt::Microsoft::UI::WindowId windowId = winrt::Microsoft::UI::GetWindowIdFromWindow(hwnd);
            
            LogDebug(L"Instantiating modern WASDK FileSavePicker...");
            FileSavePicker picker(windowId);
            LogDebug(L"FileSavePicker successfully initialized");

            picker.SuggestedStartLocation(PickerLocationId::DocumentsLibrary);

            // Configure file filter based on ComboBox selection
            int filterIndex = SaveTypeComboBox().SelectedIndex();
            auto extList = winrt::single_threaded_vector<hstring>();
            hstring extLabel{ L"" };
            hstring ext{ L"" };

            if (filterIndex == 0)
            {
                ext = L".txt";
                extLabel = L"Plain Text";
            }
            else if (filterIndex == 1)
            {
                ext = L".json";
                extLabel = L"JSON Structure";
            }
            else if (filterIndex == 2)
            {
                ext = L".csv";
                extLabel = L"Comma-Separated CSV";
            }
            else if (filterIndex == 3)
            {
                ext = L".md";
                extLabel = L"Markdown Document";
            }

            extList.Append(ext);
            picker.FileTypeChoices().Insert(extLabel, extList);

            // Suggest a filename
            std::wstring suggested = SaveFileNameTextBox().Text().c_str();
            size_t dot = suggested.find_last_of(L'.');
            if (dot != std::wstring::npos)
            {
                suggested = suggested.substr(0, dot);
            }
            picker.SuggestedFileName(hstring(suggested));

            LogDebug(L"Showing FileSavePicker dialog...");
            PickFileResult result = co_await picker.PickSaveFileAsync();
            LogDebug(L"FileSavePicker dialog closed");
            if (result)
            {
                hstring path = result.Path();
                hstring content = SaveContentTextBox().Text();
    

                std::wofstream outFile(path.c_str());
                if (outFile.is_open())
                {
                    outFile << content.c_str();
                    outFile.close();

                    // Switch back to UI thread before updating UI controls
                    dispatcherQueue.TryEnqueue([this, path]() {
                        SaveDiagnosticCard().Visibility(Visibility::Visible);
                        SaveNoDiagnosticCard().Visibility(Visibility::Collapsed);
                        
                        SaveDiagnosticIcon().Data(parseGeometry(L"M9 16.17L4.83 12l-1.42 1.41L9 19 21 7l-1.41-1.41z"));
                        SaveDiagnosticIcon().Foreground(SolidColorBrush(Windows::UI::Color{ 255, 60, 200, 100 })); // Green
                        
                        SaveDiagnosticTitle().Text(L"Content Saved Successfully");
                        SaveDiagnosticMessage().Text(L"Content successfully committed to path: \n" + path);

                        AnimationHelper::AnimateEntrance(SaveDiagnosticCard(), std::chrono::milliseconds(0), std::chrono::milliseconds(350));
                    });
                }
                else
                {
                    throw winrt::hresult_access_denied(L"Unable to write to file system path.");
                }
            }
        }
        catch (winrt::hresult_error const& ex)
        {
            LogDebug(L"OnSaveFileClick crashed with exception: " + std::wstring(ex.message().c_str()));
            
            // Switch back to UI thread before updating UI controls
            dispatcherQueue.TryEnqueue([this, msg = ex.message()]() {
                SaveDiagnosticCard().Visibility(Visibility::Visible);
                SaveNoDiagnosticCard().Visibility(Visibility::Collapsed);
                                SaveDiagnosticIcon().Data(parseGeometry(L"M12 2C6.48 2 2 6.48 2 12s4.48 10 10 10 10-4.48 10-10S17.52 2 12 2zm1 15h-2v-2h2v2zm0-4h-2V7h2v6z"));
                SaveDiagnosticIcon().Foreground(SolidColorBrush(Windows::UI::Color{ 255, 240, 80, 80 })); // Red
                
                SaveDiagnosticTitle().Text(L"Save Operation Failed");
                SaveDiagnosticMessage().Text(L"An error occurred writing to file: " + msg);

                AnimationHelper::AnimateEntrance(SaveDiagnosticCard(), std::chrono::milliseconds(0), std::chrono::milliseconds(350));
            });
        }
    }
}
