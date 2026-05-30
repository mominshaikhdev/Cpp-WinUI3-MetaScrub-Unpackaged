#include "pch.h"
#include "SettingsPage.xaml.h"

#include <dwmapi.h>

#include "SettingsPage.xaml.g.h"

namespace winrt::MetaScrub::implementation
{
    template <typename D, typename... I>
    void SettingsPageT<D, I...>::InitializeComponent()
    {
        if (!_contentLoaded)
        {
            _contentLoaded = true;
            ::winrt::Windows::Foundation::Uri resourceLocator{ L"ms-appx:///SettingsPage.xaml" };
            ::winrt::Microsoft::UI::Xaml::Application::LoadComponent(*this, resourceLocator);
            
            if (auto root = this->Content().try_as<::winrt::Microsoft::UI::Xaml::FrameworkElement>())
            {
                _ThemeComboBox = root.FindName(L"ThemeComboBox").try_as<::winrt::Microsoft::UI::Xaml::Controls::ComboBox>();
                _CompactToggle = root.FindName(L"CompactToggle").try_as<::winrt::Microsoft::UI::Xaml::Controls::ToggleSwitch>();
            }
        }
    }

    template <typename D, typename... I>
    void SettingsPageT<D, I...>::Connect(int32_t, IInspectable const&)
    {
        _contentLoaded = true;
    }

    template <typename D, typename... I>
    ::winrt::Microsoft::UI::Xaml::Markup::IComponentConnector SettingsPageT<D, I...>::GetBindingConnector(int32_t, IInspectable const&)
    {
        return nullptr;
    }

    template <typename D, typename... I>
    void SettingsPageT<D, I...>::UnloadObject(::winrt::Microsoft::UI::Xaml::DependencyObject const&)
    {
    }

    template <typename D, typename... I>
    void SettingsPageT<D, I...>::DisconnectUnloadedObject(int32_t)
    {
    }

    template struct SettingsPageT<struct SettingsPage>;
}
using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;

namespace winrt::MetaScrub::implementation
{
    static void UpdateSpacingResources(bool isCompact)
    {
        auto resources = winrt::Microsoft::UI::Xaml::Application::Current().Resources();
        if (isCompact)
        {
            resources.Insert(winrt::box_value(L"PagePadding"), winrt::box_value(winrt::Microsoft::UI::Xaml::Thickness{ 20.0, 12.0, 20.0, 20.0 }));
            resources.Insert(winrt::box_value(L"CardPadding"), winrt::box_value(winrt::Microsoft::UI::Xaml::Thickness{ 12.0, 12.0, 12.0, 12.0 }));
            resources.Insert(winrt::box_value(L"InnerCardPadding"), winrt::box_value(winrt::Microsoft::UI::Xaml::Thickness{ 10.0, 10.0, 10.0, 10.0 }));
            resources.Insert(winrt::box_value(L"LayoutSpacing"), winrt::box_value(12.0));
            resources.Insert(winrt::box_value(L"ElementSpacing"), winrt::box_value(8.0));
            resources.Insert(winrt::box_value(L"CardSpacing"), winrt::box_value(6.0));
        }
        else
        {
            resources.Insert(winrt::box_value(L"PagePadding"), winrt::box_value(winrt::Microsoft::UI::Xaml::Thickness{ 40.0, 24.0, 40.0, 40.0 }));
            resources.Insert(winrt::box_value(L"CardPadding"), winrt::box_value(winrt::Microsoft::UI::Xaml::Thickness{ 20.0, 20.0, 20.0, 20.0 }));
            resources.Insert(winrt::box_value(L"InnerCardPadding"), winrt::box_value(winrt::Microsoft::UI::Xaml::Thickness{ 16.0, 16.0, 16.0, 16.0 }));
            resources.Insert(winrt::box_value(L"LayoutSpacing"), winrt::box_value(24.0));
            resources.Insert(winrt::box_value(L"ElementSpacing"), winrt::box_value(16.0));
            resources.Insert(winrt::box_value(L"CardSpacing"), winrt::box_value(12.0));
        }
    }

    static void UpdateTitleBarTheme(bool isDark)
    {
        HWND hwnd = winrt::MetaScrub::implementation::App::GetMainWindowHwnd();
        if (!hwnd) return;

        try
        {
            BOOL useDark = isDark ? TRUE : FALSE;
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
                    SetPreferredAppMode(isDark ? PreferredAppMode::ForceDark : PreferredAppMode::ForceLight);
                }
                if (AllowDarkModeForWindow)
                {
                    AllowDarkModeForWindow(hwnd, isDark ? TRUE : FALSE);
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
                    
                    if (isDark)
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
    }

    void SettingsPage::OnThemeChanged(
        [[maybe_unused]] Windows::Foundation::IInspectable const& sender,
        [[maybe_unused]] SelectionChangedEventArgs const& e)
    {
        auto comboBox = sender.try_as<ComboBox>();
        if (!comboBox) return;

        auto selectedIndex = comboBox.SelectedIndex();
        if (selectedIndex < 0 || selectedIndex > 2) return;

        ElementTheme theme = ElementTheme::Default;
        switch (selectedIndex)
        {
        case 0: theme = ElementTheme::Default; break;  // System
        case 1: theme = ElementTheme::Light;   break;
        case 2: theme = ElementTheme::Dark;    break;
        }

        // Apply the theme to the entire window (XamlRoot) if available, otherwise fallback to page content
        if (auto xamlRoot = this->XamlRoot())
        {
            if (auto windowRoot = xamlRoot.Content().try_as<FrameworkElement>())
            {
                if (windowRoot.RequestedTheme() != theme)
                {
                    windowRoot.RequestedTheme(theme);
                }

                // Dynamically sync the system menu and caption buttons
                bool isDark = false;
                if (theme == ElementTheme::Dark)
                {
                    isDark = true;
                }
                else if (theme == ElementTheme::Light)
                {
                    isDark = false;
                }
                else
                {
                    try
                    {
                        auto appTheme = Application::Current().RequestedTheme();
                        isDark = (appTheme == ApplicationTheme::Dark);
                    }
                    catch (...) {}
                }
                UpdateTitleBarTheme(isDark);
                return;
            }
        }

        if (auto root = this->Content().try_as<FrameworkElement>())
        {
            if (root.RequestedTheme() != theme)
            {
                root.RequestedTheme(theme);
            }
        }
    }

    void SettingsPage::OnPageLoaded(
        [[maybe_unused]] Windows::Foundation::IInspectable const& sender,
        [[maybe_unused]] RoutedEventArgs const& e)
    {
        // 0. Resolve named elements dynamically and set their initial spacing based on compact mode setting
        bool isCompactActive = false;
        if (auto xamlRoot = this->XamlRoot())
        {
            if (auto windowRoot = xamlRoot.Content().try_as<FrameworkElement>())
            {
                auto merged = windowRoot.Resources().MergedDictionaries();
                for (uint32_t i = 0; i < merged.Size(); ++i)
                {
                    auto dict = merged.GetAt(i);
                    if (dict.Source() && dict.Source().ToString() == L"ms-appx:///Microsoft.UI.Xaml/DensityStyles/Compact.xaml")
                    {
                        isCompactActive = true;
                        break;
                    }
                }
            }
        }

        if (auto root = this->Content().try_as<FrameworkElement>())
        {
            m_pageScrollViewer = root.FindName(L"PageScrollViewer").try_as<ScrollViewer>();
            m_mainStackPanel = root.FindName(L"MainStackPanel").try_as<StackPanel>();
            m_card1 = root.FindName(L"Card1").try_as<Border>();
            m_card3 = root.FindName(L"Card3").try_as<Border>();
        }

        if (m_pageScrollViewer) m_pageScrollViewer.Padding(isCompactActive ? Thickness{ 20, 12, 20, 20 } : Thickness{ 40, 24, 40, 40 });
        if (m_mainStackPanel) m_mainStackPanel.Spacing(isCompactActive ? 12.0 : 24.0);
        if (m_card1) m_card1.Padding(isCompactActive ? Thickness{ 12, 12, 12, 12 } : Thickness{ 20, 20, 20, 20 });
        if (m_card3) m_card3.Padding(isCompactActive ? Thickness{ 12, 12, 12, 12 } : Thickness{ 20, 20, 20, 20 });

        // 1. Initialize Theme ComboBox selection
        if (auto comboBox = ThemeComboBox())
        {
            ElementTheme activeTheme = ElementTheme::Default;
            if (auto xamlRoot = this->XamlRoot())
            {
                if (auto windowRoot = xamlRoot.Content().try_as<FrameworkElement>())
                {
                    activeTheme = windowRoot.RequestedTheme();

                    // Sync the HWND immersive dark mode attribute and caption buttons
                    bool isDark = false;
                    if (activeTheme == ElementTheme::Dark)
                    {
                        isDark = true;
                    }
                    else if (activeTheme == ElementTheme::Light)
                    {
                        isDark = false;
                    }
                    else
                    {
                        try
                        {
                            auto appTheme = Application::Current().RequestedTheme();
                            isDark = (appTheme == ApplicationTheme::Dark);
                        }
                        catch (...) {}
                    }
                    UpdateTitleBarTheme(isDark);
                }
            }
            else if (auto root = this->Content().try_as<FrameworkElement>())
            {
                activeTheme = root.RequestedTheme();
            }

            int selectedIdx = 0;
            switch (activeTheme)
            {
            case ElementTheme::Default: selectedIdx = 0; break;
            case ElementTheme::Light:   selectedIdx = 1; break;
            case ElementTheme::Dark:    selectedIdx = 2; break;
            }
            comboBox.SelectedIndex(selectedIdx);

            // Register SelectionChanged event handler
            comboBox.SelectionChanged({ this, &SettingsPage::OnThemeChanged });
        }

        // 2. Initialize Compact Mode ToggleSwitch selection
        if (auto compactToggle = CompactToggle())
        {
            bool isCompactActive = false;
            if (auto xamlRoot = this->XamlRoot())
            {
                if (auto windowRoot = xamlRoot.Content().try_as<FrameworkElement>())
                {
                    auto merged = windowRoot.Resources().MergedDictionaries();
                    for (uint32_t i = 0; i < merged.Size(); ++i)
                    {
                        auto dict = merged.GetAt(i);
                        if (dict.Source() && dict.Source().ToString() == L"ms-appx:///Microsoft.UI.Xaml/DensityStyles/Compact.xaml")
                        {
                            isCompactActive = true;
                            break;
                        }
                    }
                
                    UpdateSpacingResources(isCompactActive);
                }
            }
            compactToggle.IsOn(isCompactActive);

            // Register Toggled event handler
            compactToggle.Toggled({ this, &SettingsPage::OnCompactToggled });
        }
    }

    void SettingsPage::OnCompactToggled(
        [[maybe_unused]] Windows::Foundation::IInspectable const& sender,
        [[maybe_unused]] RoutedEventArgs const& e)
    {
        auto toggle = sender.try_as<ToggleSwitch>();
        if (!toggle) return;

        bool isCompact = toggle.IsOn();
        
        auto xamlRoot = this->XamlRoot();
        if (!xamlRoot) return;

        auto windowRoot = xamlRoot.Content().try_as<FrameworkElement>();
        if (!windowRoot) return;

        auto merged = windowRoot.Resources().MergedDictionaries();

        if (isCompact)
        {
            bool found = false;
            for (uint32_t i = 0; i < merged.Size(); ++i)
            {
                auto dict = merged.GetAt(i);
                if (dict.Source() && dict.Source().ToString() == L"ms-appx:///Microsoft.UI.Xaml/DensityStyles/Compact.xaml")
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                ResourceDictionary compactDict;
                compactDict.Source(winrt::Windows::Foundation::Uri(L"ms-appx:///Microsoft.UI.Xaml/DensityStyles/Compact.xaml"));
                merged.Append(compactDict);
            }
        }
        else
        {
            
            for (uint32_t i = 0; i < merged.Size(); ++i)
            {
                auto dict = merged.GetAt(i);
                if (dict.Source() && dict.Source().ToString() == L"ms-appx:///Microsoft.UI.Xaml/DensityStyles/Compact.xaml")
                {
                    merged.RemoveAt(i);
                    break;
                }
            }
        }

        UpdateSpacingResources(isCompact);

        if (m_pageScrollViewer) m_pageScrollViewer.Padding(isCompact ? Thickness{ 20, 12, 20, 20 } : Thickness{ 40, 24, 40, 40 });
        if (m_mainStackPanel) m_mainStackPanel.Spacing(isCompact ? 12.0 : 24.0);
        if (m_card1) m_card1.Padding(isCompact ? Thickness{ 12, 12, 12, 12 } : Thickness{ 20, 20, 20, 20 });
        if (m_card3) m_card3.Padding(isCompact ? Thickness{ 12, 12, 12, 12 } : Thickness{ 20, 20, 20, 20 });

        auto originalTheme = windowRoot.RequestedTheme();
        if (originalTheme == ElementTheme::Dark)
        {
            windowRoot.RequestedTheme(ElementTheme::Light);
            windowRoot.RequestedTheme(ElementTheme::Dark);
        }
        else if (originalTheme == ElementTheme::Light)
        {
            windowRoot.RequestedTheme(ElementTheme::Dark);
            windowRoot.RequestedTheme(ElementTheme::Light);
        }
        else
        {
            windowRoot.RequestedTheme(ElementTheme::Light);
            windowRoot.RequestedTheme(ElementTheme::Default);
        }
    }
}
