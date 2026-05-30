#pragma once
#include "SettingsPage.g.h"

namespace winrt::MetaScrub::implementation
{
    struct SettingsPage : SettingsPageT<SettingsPage>
    {
        SettingsPage()
        {
            InitializeComponent();
            this->Loaded({ this, &SettingsPage::OnPageLoaded });
        }

        void OnPageLoaded(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void OnThemeChanged(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::Controls::SelectionChangedEventArgs const& e);

        void OnCompactToggled(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

    private:
        winrt::Microsoft::UI::Xaml::Controls::ScrollViewer m_pageScrollViewer{ nullptr };
        winrt::Microsoft::UI::Xaml::Controls::StackPanel m_mainStackPanel{ nullptr };
        winrt::Microsoft::UI::Xaml::Controls::Border m_card1{ nullptr };
        winrt::Microsoft::UI::Xaml::Controls::Border m_card3{ nullptr };
    };
}

namespace winrt::MetaScrub::factory_implementation
{
    struct SettingsPage : SettingsPageT<SettingsPage, implementation::SettingsPage>
    {
    };
}
