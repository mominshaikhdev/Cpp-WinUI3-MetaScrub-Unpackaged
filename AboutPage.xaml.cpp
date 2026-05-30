#include "pch.h"
#include "AboutPage.xaml.h"

#include "AboutPage.xaml.g.h"

namespace winrt::MetaScrub::implementation
{
    template <typename D, typename... I>
    void AboutPageT<D, I...>::InitializeComponent()
    {
        if (!_contentLoaded)
        {
            _contentLoaded = true;
            ::winrt::Windows::Foundation::Uri resourceLocator{ L"ms-appx:///AboutPage.xaml" };
            ::winrt::Microsoft::UI::Xaml::Application::LoadComponent(*this, resourceLocator);
        }
    }

    template <typename D, typename... I>
    void AboutPageT<D, I...>::Connect(int32_t, IInspectable const&)
    {
        _contentLoaded = true;
    }

    template <typename D, typename... I>
    ::winrt::Microsoft::UI::Xaml::Markup::IComponentConnector AboutPageT<D, I...>::GetBindingConnector(int32_t, IInspectable const&)
    {
        return nullptr;
    }

    template <typename D, typename... I>
    void AboutPageT<D, I...>::UnloadObject(::winrt::Microsoft::UI::Xaml::DependencyObject const&)
    {
    }

    template <typename D, typename... I>
    void AboutPageT<D, I...>::DisconnectUnloadedObject(int32_t)
    {
    }

    template struct AboutPageT<struct AboutPage>;
}

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;

namespace winrt::MetaScrub::implementation
{
    void AboutPage::OnPageLoaded(
        [[maybe_unused]] Windows::Foundation::IInspectable const& sender,
        [[maybe_unused]] RoutedEventArgs const& e)
    {
        // 1. Resolve named elements dynamically
        if (auto root = this->Content().try_as<FrameworkElement>())
        {
            m_pageScrollViewer = root.FindName(L"PageScrollViewer").try_as<ScrollViewer>();
            m_mainStackPanel = root.FindName(L"MainStackPanel").try_as<StackPanel>();
            m_card1 = root.FindName(L"Card1").try_as<Border>();
            m_card2 = root.FindName(L"Card2").try_as<Border>();
        }

        // 2. Query compact mode setting from active Window root resources
        bool isCompact = false;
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
                        isCompact = true;
                        break;
                    }
                }
            }
        }

        // 3. Set visual dimensions programmatically based on active compact settings
        if (m_pageScrollViewer)
        {
            m_pageScrollViewer.Padding(isCompact ? Thickness{ 20, 12, 20, 20 } : Thickness{ 40, 24, 40, 40 });
        }
        if (m_mainStackPanel)
        {
            m_mainStackPanel.Spacing(isCompact ? 12.0 : 24.0);
        }
        if (m_card1)
        {
            m_card1.Padding(isCompact ? Thickness{ 12, 12, 12, 12 } : Thickness{ 20, 20, 20, 20 });
        }
        if (m_card2)
        {
            m_card2.Padding(isCompact ? Thickness{ 12, 12, 12, 12 } : Thickness{ 20, 20, 20, 20 });
        }
    }
}
