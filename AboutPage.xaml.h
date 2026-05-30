#pragma once
#include "AboutPage.g.h"

namespace winrt::MetaScrub::implementation
{
    struct AboutPage : AboutPageT<AboutPage>
    {
        AboutPage()
        {
            InitializeComponent();
            this->Loaded({ this, &AboutPage::OnPageLoaded });
        }

        void OnPageLoaded(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

    private:
        winrt::Microsoft::UI::Xaml::Controls::ScrollViewer m_pageScrollViewer{ nullptr };
        winrt::Microsoft::UI::Xaml::Controls::StackPanel m_mainStackPanel{ nullptr };
        winrt::Microsoft::UI::Xaml::Controls::Border m_card1{ nullptr };
        winrt::Microsoft::UI::Xaml::Controls::Border m_card2{ nullptr };
    };
}

namespace winrt::MetaScrub::factory_implementation
{
    struct AboutPage : AboutPageT<AboutPage, implementation::AboutPage>
    {
    };
}
