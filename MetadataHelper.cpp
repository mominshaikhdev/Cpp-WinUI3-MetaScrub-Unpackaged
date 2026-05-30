#include "pch.h"
#include "MetadataHelper.h"
#include <windows.h>
#include <propsys.h>
#include <propkey.h>
#include <propvarutil.h>
#include <shlwapi.h>
#include <shlobj.h>

#pragma comment(lib, "Propsys.lib")
#pragma comment(lib, "Shlwapi.lib")
#pragma comment(lib, "Shell32.lib")

#include <locale>
#include <codecvt>
#include <iostream>
#include <filesystem>
#include <algorithm>

#include <exiv2/exiv2.hpp>
#include <taglib/fileref.h>
#include <taglib/tag.h>
#include <taglib/tstring.h>

// Conversions
std::string wstring_to_utf8(const std::wstring& wstr)
{
    if (wstr.empty()) return std::string();
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
    std::string strTo(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);
    return strTo;
}

std::wstring utf8_to_wstring(const std::string& str)
{
    if (str.empty()) return std::wstring();
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
    std::wstring wstrTo(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstrTo[0], size_needed);
    return wstrTo;
}

// File Extensions Checks
bool MetadataHelper::IsImageFile(const std::wstring& ext)
{
    std::wstring lower = ext;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return (lower == L".jpg" || lower == L".jpeg" || lower == L".png" || lower == L".tiff" || lower == L".tif" || lower == L".webp");
}

bool MetadataHelper::IsAudioFile(const std::wstring& ext)
{
    std::wstring lower = ext;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return (lower == L".mp3" || lower == L".flac" || lower == L".wav" || lower == L".ogg" || lower == L".m4a" || lower == L".wma");
}

// Read All Metadata
std::vector<MetadataHelper::TagEntry> MetadataHelper::ReadAllMetadata(const std::wstring& filePath)
{
    std::vector<TagEntry> tags;
    std::wstring ext = std::filesystem::path(filePath).extension().wstring();

    try
    {
        if (IsImageFile(ext))
        {
            auto imgTags = ReadImageMetadata(filePath);
            tags.insert(tags.end(), imgTags.begin(), imgTags.end());
        }
        else if (IsAudioFile(ext))
        {
            auto audioTags = ReadAudioMetadata(filePath);
            tags.insert(tags.end(), audioTags.begin(), audioTags.end());
        }

        // Always read standard OS shell properties as a fallback / supplement
        auto shellTags = ReadShellProperties(filePath);
        tags.insert(tags.end(), shellTags.begin(), shellTags.end());
    }
    catch (...)
    {
       
    }

    return tags;
}

// Write Metadata
bool MetadataHelper::WriteMetadata(const std::wstring& filePath, const std::vector<TagEntry>& tags)
{
    std::wstring ext = std::filesystem::path(filePath).extension().wstring();
    bool success = true;

    try
    {
        if (IsImageFile(ext))
        {
            success &= WriteImageMetadata(filePath, tags);
        }
        else if (IsAudioFile(ext))
        {
            success &= WriteAudioMetadata(filePath, tags);
        }

        // Write to property store for standard shell properties
        PIDLIST_ABSOLUTE pidl = nullptr;
        HRESULT hr = SHParseDisplayName(filePath.c_str(), nullptr, &pidl, 0, nullptr);
        if (SUCCEEDED(hr))
        {
            IPropertyStore* store = nullptr;
            hr = SHGetPropertyStoreFromParsingName(filePath.c_str(), nullptr, GPS_READWRITE, IID_PPV_ARGS(&store));
            if (SUCCEEDED(hr))
            {
                for (const auto& tag : tags)
                {
                    if (tag.category == L"Shell")
                    {
                        PROPVARIANT propvar;
                        PropVariantInit(&propvar);
                        
                        PROPERTYKEY key;
                        if (tag.key == L"Title" && SUCCEEDED(PSGetPropertyKeyFromName(L"System.Title", &key)))
                        {
                            InitPropVariantFromString(tag.value.c_str(), &propvar);
                            store->SetValue(key, propvar);
                        }
                        else if (tag.key == L"Author" && SUCCEEDED(PSGetPropertyKeyFromName(L"System.Author", &key)))
                        {
                            // System.Author is typically a multi-string value
                            const wchar_t* authorPtr = tag.value.c_str();
                            InitPropVariantFromStringVector(&authorPtr, 1, &propvar);
                            store->SetValue(key, propvar);
                        }
                        else if (tag.key == L"Comment" && SUCCEEDED(PSGetPropertyKeyFromName(L"System.Comment", &key)))
                        {
                            InitPropVariantFromString(tag.value.c_str(), &propvar);
                            store->SetValue(key, propvar);
                        }
                        else if (tag.key == L"Subject" && SUCCEEDED(PSGetPropertyKeyFromName(L"System.Subject", &key)))
                        {
                            InitPropVariantFromString(tag.value.c_str(), &propvar);
                            store->SetValue(key, propvar);
                        }
                        else if (tag.key == L"Keywords" && SUCCEEDED(PSGetPropertyKeyFromName(L"System.Keywords", &key)))
                        {
                            InitPropVariantFromString(tag.value.c_str(), &propvar);
                            store->SetValue(key, propvar);
                        }
                        PropVariantClear(&propvar);
                    }
                }
                store->Commit();
                store->Release();
            }
            CoTaskMemFree(pidl);
        }
    }
    catch (...)
    {
        success = false;
    }

    return success;
}

// Strip All Metadata
bool MetadataHelper::StripAllMetadata(const std::wstring& filePath)
{
    bool success = true;
    std::wstring ext = std::filesystem::path(filePath).extension().wstring();

    try
    {
        if (IsImageFile(ext))
        {
            success &= StripImageMetadata(filePath);
        }
        else if (IsAudioFile(ext))
        {
            success &= StripAudioMetadata(filePath);
        }

        // Strip OS property store
        success &= StripShellProperties(filePath);

        // Strip NTFS alternate streams (Zone.Identifier etc.)
        success &= StripAlternateDataStreams(filePath);
    }
    catch (...)
    {
        success = false;
    }

    return success;
}


// Image Metadata (Exiv2)

std::vector<MetadataHelper::TagEntry> MetadataHelper::ReadImageMetadata(const std::wstring& path)
{
    std::vector<TagEntry> tags;
    try
    {
        std::string narrowPath = wstring_to_utf8(path);
        Exiv2::Image::UniquePtr image = Exiv2::ImageFactory::open(narrowPath);
        if (!image.get()) return tags;

        image->readMetadata();

        // 1. EXIF
        Exiv2::ExifData &exifData = image->exifData();
        for (auto i = exifData.begin(); i != exifData.end(); ++i)
        {
            TagEntry tag;
            tag.category = L"EXIF";
            tag.key = utf8_to_wstring(i->key());
            tag.value = utf8_to_wstring(i->toString());
            tag.editable = true;
            tags.push_back(tag);
        }

        // 2. IPTC
        Exiv2::IptcData &iptcData = image->iptcData();
        for (auto i = iptcData.begin(); i != iptcData.end(); ++i)
        {
            TagEntry tag;
            tag.category = L"IPTC";
            tag.key = utf8_to_wstring(i->key());
            tag.value = utf8_to_wstring(i->toString());
            tag.editable = true;
            tags.push_back(tag);
        }

        // 3. XMP
        Exiv2::XmpData &xmpData = image->xmpData();
        for (auto i = xmpData.begin(); i != xmpData.end(); ++i)
        {
            TagEntry tag;
            tag.category = L"XMP";
            tag.key = utf8_to_wstring(i->key());
            tag.value = utf8_to_wstring(i->toString());
            tag.editable = true;
            tags.push_back(tag);
        }
    }
    catch (...) {}

    return tags;
}

bool MetadataHelper::WriteImageMetadata(const std::wstring& path, const std::vector<TagEntry>& tags)
{
    try
    {
        std::string narrowPath = wstring_to_utf8(path);
        Exiv2::Image::UniquePtr image = Exiv2::ImageFactory::open(narrowPath);
        if (!image.get()) return false;

        image->readMetadata();

        for (const auto& tag : tags)
        {
            std::string nKey = wstring_to_utf8(tag.key);
            std::string nVal = wstring_to_utf8(tag.value);

            if (tag.category == L"EXIF")
            {
                Exiv2::ExifKey exifKey(nKey);
                image->exifData()[nKey] = nVal;
            }
            else if (tag.category == L"IPTC")
            {
                Exiv2::IptcKey iptcKey(nKey);
                image->iptcData()[nKey] = nVal;
            }
            else if (tag.category == L"XMP")
            {
                Exiv2::XmpKey xmpKey(nKey);
                image->xmpData()[nKey] = nVal;
            }
        }

        image->writeMetadata();
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool MetadataHelper::StripImageMetadata(const std::wstring& path)
{
    try
    {
        std::string narrowPath = wstring_to_utf8(path);
        Exiv2::Image::UniquePtr image = Exiv2::ImageFactory::open(narrowPath);
        if (!image.get()) return false;

        image->clearExifData();
        image->clearIptcData();
        image->clearXmpData();
        image->writeMetadata();
        return true;
    }
    catch (...)
    {
        return false;
    }
}


// Audio Metadata (TagLib)

std::vector<MetadataHelper::TagEntry> MetadataHelper::ReadAudioMetadata(const std::wstring& path)
{
    std::vector<TagEntry> tags;
    try
    {
        TagLib::FileRef f(path.c_str());
        if (!f.isNull() && f.tag())
        {
            TagLib::Tag *tag = f.tag();

            auto addTag = [&](const std::wstring& key, const TagLib::String& val) {
                TagEntry entry;
                entry.category = L"Audio";
                entry.key = key;
                entry.value = val.toWString();
                entry.editable = true;
                tags.push_back(entry);
            };

            addTag(L"Title", tag->title());
            addTag(L"Artist", tag->artist());
            addTag(L"Album", tag->album());
            addTag(L"Comment", tag->comment());
            addTag(L"Genre", tag->genre());
            addTag(L"Year", TagLib::String::number(tag->year()));
            addTag(L"Track", TagLib::String::number(tag->track()));
        }
    }
    catch (...) {}

    return tags;
}

bool MetadataHelper::WriteAudioMetadata(const std::wstring& path, const std::vector<TagEntry>& tags)
{
    try
    {
        TagLib::FileRef f(path.c_str());
        if (!f.isNull() && f.tag())
        {
            TagLib::Tag *tag = f.tag();
            for (const auto& entry : tags)
            {
                if (entry.category == L"Audio")
                {
                    TagLib::String val(entry.value.c_str());
                    if (entry.key == L"Title") tag->setTitle(val);
                    else if (entry.key == L"Artist") tag->setArtist(val);
                    else if (entry.key == L"Album") tag->setAlbum(val);
                    else if (entry.key == L"Comment") tag->setComment(val);
                    else if (entry.key == L"Genre") tag->setGenre(val);
                    else if (entry.key == L"Year") tag->setYear(std::stoi(entry.value));
                    else if (entry.key == L"Track") tag->setTrack(std::stoi(entry.value));
                }
            }
            return f.save();
        }
    }
    catch (...) {}
    return false;
}

bool MetadataHelper::StripAudioMetadata(const std::wstring& path)
{
    try
    {
        TagLib::FileRef f(path.c_str());
        if (!f.isNull() && f.tag())
        {
            TagLib::Tag *tag = f.tag();
            tag->setTitle(TagLib::String());
            tag->setArtist(TagLib::String());
            tag->setAlbum(TagLib::String());
            tag->setComment(TagLib::String());
            tag->setGenre(TagLib::String());
            tag->setYear(0);
            tag->setTrack(0);
            return f.save();
        }
    }
    catch (...) {}
    return false;
}

// Windows Property Store Properties

std::vector<MetadataHelper::TagEntry> MetadataHelper::ReadShellProperties(const std::wstring& path)
{
    std::vector<TagEntry> tags;
    IPropertyStore* store = nullptr;
    HRESULT hr = SHGetPropertyStoreFromParsingName(path.c_str(), nullptr, GPS_DEFAULT, IID_PPV_ARGS(&store));
    if (SUCCEEDED(hr))
    {
        auto addProperty = [&](const std::wstring& label, PROPERTYKEY key) {
            PROPVARIANT propvar;
            PropVariantInit(&propvar);
            if (SUCCEEDED(store->GetValue(key, &propvar)))
            {
                PWSTR valueStr = nullptr;
                if (SUCCEEDED(PSFormatForDisplayAlloc(key, propvar, PDFF_DEFAULT, &valueStr)) && valueStr)
                {
                    if (wcslen(valueStr) > 0)
                    {
                        TagEntry entry;
                        entry.category = L"Shell";
                        entry.key = label;
                        entry.value = valueStr;
                        entry.editable = true;
                        tags.push_back(entry);
                    }
                    CoTaskMemFree(valueStr);
                }
            }
            PropVariantClear(&propvar);
        };

        PROPERTYKEY keyTitle, keyAuthor, keyComment, keySubject, keyKeywords;
        if (SUCCEEDED(PSGetPropertyKeyFromName(L"System.Title", &keyTitle))) addProperty(L"Title", keyTitle);
        if (SUCCEEDED(PSGetPropertyKeyFromName(L"System.Author", &keyAuthor))) addProperty(L"Author", keyAuthor);
        if (SUCCEEDED(PSGetPropertyKeyFromName(L"System.Comment", &keyComment))) addProperty(L"Comment", keyComment);
        if (SUCCEEDED(PSGetPropertyKeyFromName(L"System.Subject", &keySubject))) addProperty(L"Subject", keySubject);
        if (SUCCEEDED(PSGetPropertyKeyFromName(L"System.Keywords", &keyKeywords))) addProperty(L"Keywords", keyKeywords);

        store->Release();
    }
    return tags;
}

bool MetadataHelper::StripShellProperties(const std::wstring& path)
{
    IPropertyStore* store = nullptr;
    HRESULT hr = SHGetPropertyStoreFromParsingName(path.c_str(), nullptr, GPS_READWRITE, IID_PPV_ARGS(&store));
    if (SUCCEEDED(hr))
    {
        auto clearProperty = [&](PROPERTYKEY key) {
            PROPVARIANT propvar;
            PropVariantInit(&propvar); // VT_EMPTY
            store->SetValue(key, propvar);
            PropVariantClear(&propvar);
        };

        PROPERTYKEY keyTitle, keyAuthor, keyComment, keySubject, keyKeywords;
        if (SUCCEEDED(PSGetPropertyKeyFromName(L"System.Title", &keyTitle))) clearProperty(keyTitle);
        if (SUCCEEDED(PSGetPropertyKeyFromName(L"System.Author", &keyAuthor))) clearProperty(keyAuthor);
        if (SUCCEEDED(PSGetPropertyKeyFromName(L"System.Comment", &keyComment))) clearProperty(keyComment);
        if (SUCCEEDED(PSGetPropertyKeyFromName(L"System.Subject", &keySubject))) clearProperty(keySubject);
        if (SUCCEEDED(PSGetPropertyKeyFromName(L"System.Keywords", &keyKeywords))) clearProperty(keyKeywords);

        store->Commit();
        store->Release();
        return true;
    }
    return false;
}

// Alternate Data Streams (ADS) Stripping

bool MetadataHelper::StripAlternateDataStreams(const std::wstring& path)
{
    WIN32_FIND_STREAM_DATA streamData;
    HANDLE hFind = FindFirstStreamW(path.c_str(), FindStreamInfoStandard, &streamData, 0);
    if (hFind == INVALID_HANDLE_VALUE) return true; // No streams or error

    std::vector<std::wstring> streamsToDelete;
    do
    {
        std::wstring streamName = streamData.cStreamName;
        
        if (streamName != L"::$DATA" && streamName.find(L":$DATA") != std::wstring::npos)
        {
            streamsToDelete.push_back(streamName);
        }
    } while (FindNextStreamW(hFind, &streamData));
    FindClose(hFind);

    bool success = true;
    for (const auto& stream : streamsToDelete)
    {
        std::wstring fullStreamPath = path + stream;
        if (!DeleteFileW(fullStreamPath.c_str()))
        {
            success = false;
        }
    }

    return success;
}
