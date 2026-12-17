#include "pch.h"
#include "MainWindow.xaml.h"
#include "HomePage.xaml.h"
#include "PickersPage.xaml.h"
#include "AboutPage.xaml.h"
#include "SettingsPage.xaml.h"

#include "MainWindow.xaml.g.h"
#include <winrt/Windows.Web.Http.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Microsoft.UI.Xaml.Media.Imaging.h>
#include "AnimationHelper.h"

#include <fstream>
#include <iomanip>
#include <sstream>

#include <dwmapi.h>
#pragma comment(lib, "User32.lib")
#pragma comment(lib, "dwmapi.lib")

#include <winhttp.h>
#include <thread>
#include <vector>
#pragma comment(lib, "winhttp.lib")

namespace winrt::MetaScrub::implementation
{
    template <typename D, typename... I>
    void MainWindowT<D, I...>::InitializeComponent()
    {
        if (!_contentLoaded)
        {
            _contentLoaded = true;
            ::winrt::Windows::Foundation::Uri resourceLocator{ L"ms-appx:///MainWindow.xaml" };
            ::winrt::Microsoft::UI::Xaml::Application::LoadComponent(*this, resourceLocator);
            
            // Dynamically look up and bind visual elements from our XAML
            if (auto rootGrid = this->Content().try_as<::winrt::Microsoft::UI::Xaml::Controls::Grid>())
            {
                _AppTitleBar = rootGrid.FindName(L"AppTitleBar").try_as<::winrt::Microsoft::UI::Xaml::Controls::Grid>();
                _NavView = rootGrid.FindName(L"NavView").try_as<::winrt::Microsoft::UI::Xaml::Controls::NavigationView>();
                _ContentFrame = rootGrid.FindName(L"ContentFrame").try_as<::winrt::Microsoft::UI::Xaml::Controls::Frame>();
                _BackgroundImage = rootGrid.FindName(L"BackgroundImage").try_as<::winrt::Microsoft::UI::Xaml::Controls::Image>();
                _BackgroundOverlay = rootGrid.FindName(L"BackgroundOverlay").try_as<::winrt::Microsoft::UI::Xaml::Controls::Grid>();
            }
        }
    }

    template <typename D, typename... I>
    void MainWindowT<D, I...>::Connect(int32_t, IInspectable const&)
    {
        _contentLoaded = true;
    }

    template <typename D, typename... I>
    ::winrt::Microsoft::UI::Xaml::Markup::IComponentConnector MainWindowT<D, I...>::GetBindingConnector(int32_t, IInspectable const&)
    {
        return nullptr;
    }

    template <typename D, typename... I>
    void MainWindowT<D, I...>::UnloadObject(::winrt::Microsoft::UI::Xaml::DependencyObject const&)
    {
    }

    template <typename D, typename... I>
    void MainWindowT<D, I...>::DisconnectUnloadedObject(int32_t)
    {
    }

    template struct MainWindowT<struct MainWindow>;
}

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Xaml::Media;

namespace
{
    std::string HttpGetRequest(const std::wstring& server, const std::wstring& path, bool secure, DWORD timeoutMs)
    {
        std::string response;
        HINTERNET hSession = ::WinHttpOpen(L"MetaScrub/1.0",
                                          WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                          WINHTTP_NO_PROXY_NAME,
                                          WINHTTP_NO_PROXY_BYPASS, 0);
        if (!hSession) return "";

        ::WinHttpSetTimeouts(hSession, timeoutMs, timeoutMs, timeoutMs, timeoutMs);

        HINTERNET hConnect = ::WinHttpConnect(hSession, server.c_str(), secure ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT, 0);
        if (!hConnect)
        {
            ::WinHttpCloseHandle(hSession);
            return "";
        }

        DWORD flags = secure ? WINHTTP_FLAG_SECURE : 0;
        HINTERNET hRequest = ::WinHttpOpenRequest(hConnect, L"GET", path.c_str(), NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
        if (!hRequest)
        {
            ::WinHttpCloseHandle(hConnect);
            ::WinHttpCloseHandle(hSession);
            return "";
        }

        BOOL bResults = ::WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0);
        if (bResults)
        {
            bResults = ::WinHttpReceiveResponse(hRequest, NULL);
        }

        if (bResults)
        {
            DWORD dwSize = 0;
            do
            {
                dwSize = 0;
                if (!::WinHttpQueryDataAvailable(hRequest, &dwSize))
                    break;

                if (dwSize == 0)
                    break;

                std::vector<char> buffer(dwSize);
                DWORD dwDownloaded = 0;
                if (!::WinHttpReadData(hRequest, buffer.data(), dwSize, &dwDownloaded))
                    break;

                response.append(buffer.data(), dwDownloaded);
            } while (dwSize > 0);
        }

        ::WinHttpCloseHandle(hRequest);
        ::WinHttpCloseHandle(hConnect);
        ::WinHttpCloseHandle(hSession);

        return response;
    }

    bool HttpDownloadFile(const std::wstring& server, const std::wstring& path, bool secure, const std::wstring& destFilePath, DWORD timeoutMs)
    {
        HINTERNET hSession = ::WinHttpOpen(L"MetaScrub/1.0",
                                          WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                          WINHTTP_NO_PROXY_NAME,
                                          WINHTTP_NO_PROXY_BYPASS, 0);
        if (!hSession) return false;

        ::WinHttpSetTimeouts(hSession, timeoutMs, timeoutMs, timeoutMs, timeoutMs);

        HINTERNET hConnect = ::WinHttpConnect(hSession, server.c_str(), secure ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT, 0);
        if (!hConnect)
        {
            ::WinHttpCloseHandle(hSession);
            return false;
        }

        DWORD flags = secure ? WINHTTP_FLAG_SECURE : 0;
        HINTERNET hRequest = ::WinHttpOpenRequest(hConnect, L"GET", path.c_str(), NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
        if (!hRequest)
        {
            ::WinHttpCloseHandle(hConnect);
            ::WinHttpCloseHandle(hSession);
            return false;
        }

        BOOL bResults = ::WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0);
        if (bResults)
        {
            bResults = ::WinHttpReceiveResponse(hRequest, NULL);
        }

        bool success = false;
        if (bResults)
        {
            HANDLE hFile = ::CreateFileW(destFilePath.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
            if (hFile != INVALID_HANDLE_VALUE)
            {
                success = true;
                DWORD dwSize = 0;
                do
                {
                    dwSize = 0;
                    if (!::WinHttpQueryDataAvailable(hRequest, &dwSize))
                    {
                        success = false;
                        break;
                    }

                    if (dwSize == 0)
                        break;

                    std::vector<char> buffer(dwSize);
                    DWORD dwDownloaded = 0;
                    if (!::WinHttpReadData(hRequest, buffer.data(), dwSize, &dwDownloaded))
                    {
                        success = false;
                        break;
                    }

                    DWORD dwWritten = 0;
                    if (!::WriteFile(hFile, buffer.data(), dwDownloaded, &dwWritten, NULL))
                    {
                        success = false;
                        break;
                    }
                } while (dwSize > 0);

                ::CloseHandle(hFile);
                if (!success)
                {
                    ::DeleteFileW(destFilePath.c_str());
                }
            }
        }

        ::WinHttpCloseHandle(hRequest);
        ::WinHttpCloseHandle(hConnect);
        ::WinHttpCloseHandle(hSession);

        return success;
    }
}

namespace winrt::MetaScrub::implementation
{
    MainWindow::MainWindow()
    {
        InitializeComponent();

        // Event handlers wire-up
        if (auto navView = NavView())
        {
            navView.SelectionChanged({ this, &MainWindow::OnNavSelectionChanged });
            navView.Loaded({ this, &MainWindow::OnNavViewLoaded });
        }

        // Window title
        Title(L"MetaScrub");

        {
            HWND hwnd = nullptr;
            auto windowNative = this->try_as<::IWindowNative>();
            if (windowNative)
            {
                windowNative->get_WindowHandle(&hwnd);
            }
            if (!hwnd)
            {
                auto appWinId = this->AppWindow().Id();
                hwnd = winrt::Microsoft::UI::GetWindowFromWindowId(appWinId);
            }
            winrt::MetaScrub::implementation::App::SetMainWindowHwnd(hwnd);

            
            try
            {
                auto appTheme = winrt::Microsoft::UI::Xaml::Application::Current().RequestedTheme();
                BOOL useDark = (appTheme == winrt::Microsoft::UI::Xaml::ApplicationTheme::Dark) ? TRUE : FALSE;
                ::DwmSetWindowAttribute(hwnd, 20, &useDark, sizeof(useDark)); // 20 is DWMWA_USE_IMMERSIVE_DARK_MODE

                // Dynamically load uxtheme.dll to force dark system context/title-bar menus!
                HMODULE hUxTheme = ::LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
                if (hUxTheme)
                {
                    auto SetPreferredAppMode = reinterpret_cast<PreferredAppMode(WINAPI*)(PreferredAppMode)>(::GetProcAddress(hUxTheme, MAKEINTRESOURCEA(135)));
                    auto FlushMenuThemes = reinterpret_cast<void(WINAPI*)()>(::GetProcAddress(hUxTheme, MAKEINTRESOURCEA(136)));
                    auto AllowDarkModeForWindow = reinterpret_cast<BOOL(WINAPI*)(HWND, BOOL)>(::GetProcAddress(hUxTheme, MAKEINTRESOURCEA(133)));
                    
                    if (SetPreferredAppMode)
                    {
                        SetPreferredAppMode(useDark ? PreferredAppMode::ForceDark : PreferredAppMode::ForceLight);
                    }
                    if (AllowDarkModeForWindow)
                    {
                        AllowDarkModeForWindow(hwnd, useDark ? TRUE : FALSE);
                    }
                    if (FlushMenuThemes)
                    {
                        FlushMenuThemes();
                    }
                    ::FreeLibrary(hUxTheme);
                }

                winrt::Microsoft::UI::WindowId windowId = winrt::Microsoft::UI::GetWindowIdFromWindow(hwnd);
                auto appWindow = winrt::Microsoft::UI::Windowing::AppWindow::GetFromWindowId(windowId);
                if (appWindow)
                {
                    auto titleBar = appWindow.TitleBar();
                    if (titleBar && winrt::Microsoft::UI::Windowing::AppWindowTitleBar::IsCustomizationSupported())
                    {
                        titleBar.ButtonBackgroundColor(winrt::Windows::UI::Color{ 0, 0, 0, 0 });
                        titleBar.ButtonInactiveBackgroundColor(winrt::Windows::UI::Color{ 0, 0, 0, 0 });
                        
                        if (useDark)
                        {
                            titleBar.ButtonForegroundColor(winrt::Windows::UI::Color{ 255, 255, 255, 255 });
                            titleBar.ButtonHoverForegroundColor(winrt::Windows::UI::Color{ 255, 255, 255, 255 });
                            titleBar.ButtonHoverBackgroundColor(winrt::Windows::UI::Color{ 26, 255, 255, 255 });
                            titleBar.ButtonPressedForegroundColor(winrt::Windows::UI::Color{ 255, 255, 255, 255 });
                            titleBar.ButtonPressedBackgroundColor(winrt::Windows::UI::Color{ 51, 255, 255, 255 });
                            titleBar.ButtonInactiveForegroundColor(winrt::Windows::UI::Color{ 102, 255, 255, 255 });
                        }
                        else
                        {
                            titleBar.ButtonForegroundColor(winrt::Windows::UI::Color{ 255, 0, 0, 0 });
                            titleBar.ButtonHoverForegroundColor(winrt::Windows::UI::Color{ 255, 0, 0, 0 });
                            titleBar.ButtonHoverBackgroundColor(winrt::Windows::UI::Color{ 13, 0, 0, 0 });
                            titleBar.ButtonPressedForegroundColor(winrt::Windows::UI::Color{ 255, 0, 0, 0 });
                            titleBar.ButtonPressedBackgroundColor(winrt::Windows::UI::Color{ 26, 0, 0, 0 });
                            titleBar.ButtonInactiveForegroundColor(winrt::Windows::UI::Color{ 102, 0, 0, 0 });
                        }
                    }
                }
            }
            catch (...) {}

            // Log HWND to diagnostics log
            wchar_t buf[256];
            swprintf_s(buf, L"[DEBUG] MainWindow initialized HWND: 0x%zX", reinterpret_cast<size_t>(hwnd));
            WriteLogDirect(buf);
        }

        // Mica backdrop 
        MicaBackdrop micaBackdrop;
        this->SystemBackdrop(micaBackdrop);

        // Custom title bar
        ExtendsContentIntoTitleBar(true);
        SetTitleBar(AppTitleBar());

        // Window size & icon
        this->AppWindow().Resize(Windows::Graphics::SizeInt32{ 1100, 700 });
        
        HICON hIcon = static_cast<HICON>(::LoadImage(
            ::GetModuleHandle(NULL),
            MAKEINTRESOURCE(32512), // IDI_APPLICATION
            IMAGE_ICON,
            0, 0,
            LR_DEFAULTSIZE | LR_SHARED));
            
        if (!hIcon)
        {
            hIcon = static_cast<HICON>(::LoadImage(
                ::GetModuleHandle(NULL),
                MAKEINTRESOURCE(1),     // Fallback ID 1
                IMAGE_ICON,
                0, 0,
                LR_DEFAULTSIZE | LR_SHARED));
        }
        
        if (!hIcon)
        {
            hIcon = static_cast<HICON>(::LoadImage(
                ::GetModuleHandle(NULL),
                MAKEINTRESOURCE(101),   // Fallback ID 101
                IMAGE_ICON,
                0, 0,
                LR_DEFAULTSIZE | LR_SHARED));
        }
            
        if (hIcon)
        {
            try
            {
                winrt::Microsoft::UI::IconId iconId = winrt::Microsoft::UI::GetIconIdFromIcon(hIcon);
                this->AppWindow().SetIcon(iconId);
            }
            catch (...)
            {
               
            }
        }
        
        // 2. Fall back to loading from file if resource load wasn't successful
        wchar_t modulePath[MAX_PATH];
        ::GetModuleFileNameW(NULL, modulePath, MAX_PATH);
        std::wstring path(modulePath);
        std::wstring dir = path.substr(0, path.find_last_of(L"\\/"));
        std::wstring iconPath = dir + L"\\app.ico";
        
        if (!hIcon)
        {
            this->AppWindow().SetIcon(iconPath.c_str());
        }
    }

    
    void MainWindow::OnNavViewLoaded(
        [[maybe_unused]] Windows::Foundation::IInspectable const& sender,
        [[maybe_unused]] RoutedEventArgs const& e)
    {
        if (auto frame = ContentFrame())
        {
            if (frame.Content() == nullptr)
            {
                NavView().SelectedItem(NavView().MenuItems().GetAt(0));
            }
        }

        LoadCachedWallpaperAsync();
        DownloadAndApplyBingWallpaperAsync();

        if (!m_wallpaperTimer)
        {
            m_wallpaperTimer = winrt::Microsoft::UI::Xaml::DispatcherTimer();
            m_wallpaperTimer.Interval(std::chrono::hours(1)); // Refresh every 1 hour
            m_wallpaperTimer.Tick([this](auto const&, auto const&) {
                DownloadAndApplyBingWallpaperAsync();
            });
            m_wallpaperTimer.Start();
        }
    }

    
    void MainWindow::OnNavSelectionChanged(
        [[maybe_unused]] NavigationView const& sender,
        NavigationViewSelectionChangedEventArgs const& args)
    {
        if (args.IsSettingsSelected())
        {
            ContentFrame().Navigate(
                winrt::xaml_typename<MetaScrub::SettingsPage>(),
                nullptr,
                winrt::Microsoft::UI::Xaml::Media::Animation::EntranceNavigationTransitionInfo());
            return;
        }

        auto selectedItem = args.SelectedItem().try_as<NavigationViewItem>();
        if (!selectedItem) return;

        auto tag = unbox_value<hstring>(selectedItem.Tag());

        if (tag == L"home")
        {
            ContentFrame().Navigate(
                winrt::xaml_typename<MetaScrub::HomePage>(),
                nullptr,
                winrt::Microsoft::UI::Xaml::Media::Animation::EntranceNavigationTransitionInfo());
        }
        else if (tag == L"pickers")
        {
            WriteLogDirect(L"[DEBUG] Navigating to PickersPage...");
            ContentFrame().Navigate(
                winrt::xaml_typename<MetaScrub::PickersPage>(),
                nullptr,
                winrt::Microsoft::UI::Xaml::Media::Animation::EntranceNavigationTransitionInfo());
        }
        else if (tag == L"metadata")
        {
            ContentFrame().Navigate(
                winrt::xaml_typename<MetaScrub::MetadataPage>(),
                nullptr,
                winrt::Microsoft::UI::Xaml::Media::Animation::DrillInNavigationTransitionInfo());
        }
        else if (tag == L"about")
        {
            ContentFrame().Navigate(
                winrt::xaml_typename<MetaScrub::AboutPage>(),
                nullptr,
                winrt::Microsoft::UI::Xaml::Media::Animation::EntranceNavigationTransitionInfo());
        }
    }

    winrt::fire_and_forget MainWindow::LoadCachedWallpaperAsync()
    {
        try
        {
            wchar_t modulePath[MAX_PATH];
            ::GetModuleFileNameW(NULL, modulePath, MAX_PATH);
            std::wstring path(modulePath);
            std::wstring dir = path.substr(0, path.find_last_of(L"\\/"));
            std::wstring wpPath = dir + L"\\bing_wallpaper.jpg";

            DWORD attrib = ::GetFileAttributesW(wpPath.c_str());
            if (attrib != INVALID_FILE_ATTRIBUTES && !(attrib & FILE_ATTRIBUTE_DIRECTORY))
            {
                std::wstring uriPath = wpPath;
                for (auto& ch : uriPath)
                {
                    if (ch == L'\\') ch = L'/';
                }
                std::wstring fileUriStr = L"file:///" + uriPath;

                winrt::Windows::Foundation::Uri imageUri(fileUriStr);
                winrt::Microsoft::UI::Xaml::Media::Imaging::BitmapImage bitmap(imageUri);

                BackgroundImage().Source(bitmap);
                
                // Smoothly fade in the background image (1000ms)
                AnimationHelper::AnimateOpacity(BackgroundImage(), static_cast<float>(BackgroundImage().Opacity()), 1.0f, std::chrono::milliseconds(1000));
                // Smoothly blend the overlay to reveal the backdrop!
                AnimationHelper::AnimateOpacity(BackgroundOverlay(), static_cast<float>(BackgroundOverlay().Opacity()), 0.65f, std::chrono::milliseconds(1000));
            }
        }
        catch (...)
        {
            WriteLogDirect(L"[ERROR] LoadCachedWallpaperAsync failed");
        }
        co_return;
    }

    winrt::fire_and_forget MainWindow::DownloadAndApplyBingWallpaperAsync()
    {
        auto dispatcherQueue = this->DispatcherQueue();
        auto weakThis = this->get_weak();

        try
        {
            std::thread([weakThis, dispatcherQueue]() {
                try
                {
                    std::string response = HttpGetRequest(L"www.bing.com", L"/HPImageArchive.aspx?format=js&idx=0&n=1&mkt=en-US", true, 3000);
                    if (response.empty()) return;

                    size_t pos = response.find("\"url\":\"");
                    if (pos != std::string::npos)
                    {
                        size_t start = pos + 7;
                        size_t end = response.find("\"", start);
                        if (end != std::string::npos)
                        {
                            std::string urlPart = response.substr(start, end - start);
                            std::wstring wUrlPart(urlPart.begin(), urlPart.end());

                            wchar_t modulePath[MAX_PATH];
                            ::GetModuleFileNameW(NULL, modulePath, MAX_PATH);
                            std::wstring path(modulePath);
                            std::wstring dir = path.substr(0, path.find_last_of(L"\\/"));
                            std::wstring destPath = dir + L"\\bing_wallpaper.jpg";

                            bool downloaded = HttpDownloadFile(L"www.bing.com", wUrlPart, true, destPath, 5000);
                            if (downloaded)
                            {
                                dispatcherQueue.TryEnqueue([weakThis]() {
                                    try
                                    {
                                        if (auto strongThis = weakThis.get())
                                        {
                                            strongThis->LoadCachedWallpaperAsync();
                                        }
                                    }
                                    catch (...) {}
                                });
                            }
                        }
                    }
                }
                catch (...) {}
            }).detach();
        }
        catch (...) {}
        co_return;
    }
}
