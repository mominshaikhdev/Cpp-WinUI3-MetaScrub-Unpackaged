#pragma once
#include "HomePage.g.h"

namespace winrt::MetaScrub::implementation
{
    struct HomePage : HomePageT<HomePage>
    {
        HomePage() { InitializeComponent(); }
    };
}

namespace winrt::MetaScrub::factory_implementation
{
    struct HomePage : HomePageT<HomePage, implementation::HomePage>
    {
    };
}
