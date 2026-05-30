#pragma once
#include "MainWindow.g.h"

namespace winrt::MetaScrub::implementation
{
    struct MainWindow : MainWindowT<MainWindow>
    {
        MainWindow();

        void OnNavViewLoaded(
            Windows::Foundation::IInspectable const& sender,
            Microsoft::UI::Xaml::RoutedEventArgs const& e);

        void OnNavSelectionChanged(
            Microsoft::UI::Xaml::Controls::NavigationView const& sender,
            Microsoft::UI::Xaml::Controls::NavigationViewSelectionChangedEventArgs const& args);

    private:
        winrt::fire_and_forget LoadCachedWallpaperAsync();
        winrt::fire_and_forget DownloadAndApplyBingWallpaperAsync();
        winrt::Microsoft::UI::Xaml::DispatcherTimer m_wallpaperTimer{ nullptr };
    };
}

namespace winrt::MetaScrub::factory_implementation
{
    struct MainWindow : MainWindowT<MainWindow, implementation::MainWindow>
    {
    };
}
