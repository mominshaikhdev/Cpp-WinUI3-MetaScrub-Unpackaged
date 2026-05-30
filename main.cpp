#include "pch.h"
#include "App.xaml.h"
#include <winrt/Microsoft.UI.Xaml.h>

#include <fstream>
#include <string>

int __stdcall wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int)
{
    try
    {
        winrt::init_apartment(winrt::apartment_type::single_threaded);

        ::winrt::Microsoft::UI::Xaml::Application::Start([](auto&&)
        {
            try
            {
                ::winrt::make<::winrt::MetaScrub::implementation::App>();
            }
            catch (winrt::hresult_error const& ex)
            {
                wchar_t buf[512];
                swprintf_s(buf, L"App Creation Exception: 0x%08X - %s", ex.code().value, ex.message().c_str());
                WriteLogDirect(buf);
                throw;
            }
        });
    }
    catch (winrt::hresult_error const& ex)
    {
        wchar_t buf[512];
        swprintf_s(buf, L"wWinMain Exception: 0x%08X - %s", ex.code().value, ex.message().c_str());
        WriteLogDirect(buf);
        return ex.to_abi();
    }
    catch (std::exception const& ex)
    {
        char buf[512];
        sprintf_s(buf, "Standard Exception: %s", ex.what());
        WriteLogDirectA(buf);
        return -1;
    }
    catch (...)
    {
        WriteLogDirectA("Unknown Exception");
        return -1;
    }

    return 0;
}
