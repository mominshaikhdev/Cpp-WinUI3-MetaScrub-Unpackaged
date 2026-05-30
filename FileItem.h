#pragma once
#include "FileItem.g.h"

namespace winrt::MetaScrub::implementation
{
    struct FileItem : FileItemT<FileItem>
    {
        FileItem() = default;

        hstring Name() { return m_name; }
        void Name(hstring const& value) { m_name = value; }

        hstring Path() { return m_path; }
        void Path(hstring const& value) { m_path = value; }

        hstring Size() { return m_size; }
        void Size(hstring const& value) { m_size = value; }

        winrt::Windows::Storage::StorageFile FileObj() { return m_fileObj; }
        void FileObj(winrt::Windows::Storage::StorageFile const& value) { m_fileObj = value; }

    private:
        hstring m_name;
        hstring m_path;
        hstring m_size;
        winrt::Windows::Storage::StorageFile m_fileObj{ nullptr };
    };
}
namespace winrt::MetaScrub::factory_implementation
{
    struct FileItem : FileItemT<FileItem, implementation::FileItem>
    {
    };
}
