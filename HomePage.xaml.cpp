#include "pch.h"
#include "HomePage.xaml.h"

#include "HomePage.xaml.g.h"

namespace winrt::MetaScrub::implementation
{
    template <typename D, typename... I>
    void HomePageT<D, I...>::InitializeComponent()
    {
        if (!_contentLoaded)
        {
            _contentLoaded = true;
            ::winrt::Windows::Foundation::Uri resourceLocator{ L"ms-appx:///HomePage.xaml" };
            ::winrt::Microsoft::UI::Xaml::Application::LoadComponent(*this, resourceLocator);
        }
    }

    template <typename D, typename... I>
    void HomePageT<D, I...>::Connect(int32_t, IInspectable const&)
    {
        _contentLoaded = true;
    }

    template <typename D, typename... I>
    ::winrt::Microsoft::UI::Xaml::Markup::IComponentConnector HomePageT<D, I...>::GetBindingConnector(int32_t, IInspectable const&)
    {
        return nullptr;
    }

    template <typename D, typename... I>
    void HomePageT<D, I...>::UnloadObject(::winrt::Microsoft::UI::Xaml::DependencyObject const&)
    {
    }

    template <typename D, typename... I>
    void HomePageT<D, I...>::DisconnectUnloadedObject(int32_t)
    {
    }

    template struct HomePageT<struct HomePage>;
}
