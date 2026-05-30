#pragma once
#include "ExplorerItem.g.h"

namespace winrt::MetaScrub::implementation
{
    struct ExplorerItem : ExplorerItemT<ExplorerItem>
    {
        ExplorerItem() = default;

        hstring Name() { return m_name; }
        void Name(hstring const& value) { m_name = value; }

        hstring Path() { return m_path; }
        void Path(hstring const& value) { m_path = value; }

        hstring SizeString() { return m_sizeString; }
        void SizeString(hstring const& value) { m_sizeString = value; }

        hstring DateString() { return m_dateString; }
        void DateString(hstring const& value) { m_dateString = value; }

        hstring IconGlyph() { return m_iconGlyph; }
        void IconGlyph(hstring const& value) { m_iconGlyph = value; }

        hstring IconData() { return m_iconData; }
        void IconData(hstring const& value) { m_iconData = value; }

        winrt::Microsoft::UI::Xaml::Media::Brush IconColor() { return m_iconColor; }
        void IconColor(winrt::Microsoft::UI::Xaml::Media::Brush const& value) { m_iconColor = value; }

        bool IsFolder() { return m_isFolder; }
        void IsFolder(bool value) { m_isFolder = value; }

        winrt::Windows::Storage::IStorageItem ItemObj() { return m_itemObj; }
        void ItemObj(winrt::Windows::Storage::IStorageItem const& value) { m_itemObj = value; }

    private:
        hstring m_name;
        hstring m_path;
        hstring m_sizeString;
        hstring m_dateString;
        hstring m_iconGlyph;
        hstring m_iconData;
        winrt::Microsoft::UI::Xaml::Media::Brush m_iconColor{ nullptr };
        bool m_isFolder{ false };
        winrt::Windows::Storage::IStorageItem m_itemObj{ nullptr };
    };
}
namespace winrt::MetaScrub::factory_implementation
{
    struct ExplorerItem : ExplorerItemT<ExplorerItem, implementation::ExplorerItem>
    {
    };
}
