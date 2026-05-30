#pragma once
#include "MetadataEntry.g.h"

namespace winrt::MetaScrub::implementation
{
    struct MetadataEntry : MetadataEntryT<MetadataEntry>
    {
        MetadataEntry() = default;

        hstring Category() { return m_category; }
        void Category(hstring const& value) { m_category = value; }

        hstring Key() { return m_key; }
        void Key(hstring const& value) { m_key = value; }

        hstring Value() { return m_value; }
        void Value(hstring const& value) { m_value = value; }

        bool IsEditable() { return m_isEditable; }
        void IsEditable(bool value) { m_isEditable = value; }

    private:
        hstring m_category;
        hstring m_key;
        hstring m_value;
        bool m_isEditable{ true };
    };
}

namespace winrt::MetaScrub::factory_implementation
{
    struct MetadataEntry : MetadataEntryT<MetadataEntry, implementation::MetadataEntry>
    {
    };
}
