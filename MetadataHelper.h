#pragma once
#include <string>
#include <vector>

class MetadataHelper
{
public:
    struct TagEntry {
        std::wstring category;  // "EXIF", "IPTC", "XMP", "ID3", "Shell"
        std::wstring key;
        std::wstring value;
        bool editable;
    };

    // Read all metadata from any supported file
    static std::vector<TagEntry> ReadAllMetadata(const std::wstring& filePath);

    // Write modified tags back (images: Exiv2, audio: TagLib)
    static bool WriteMetadata(const std::wstring& filePath, const std::vector<TagEntry>& tags);

    // Strip ALL metadata from a file
    static bool StripAllMetadata(const std::wstring& filePath);

private:
    // Image metadata via Exiv2
    static std::vector<TagEntry> ReadImageMetadata(const std::wstring& path);
    static bool WriteImageMetadata(const std::wstring& path, const std::vector<TagEntry>& tags);
    static bool StripImageMetadata(const std::wstring& path);

    // Audio metadata via TagLib
    static std::vector<TagEntry> ReadAudioMetadata(const std::wstring& path);
    static bool WriteAudioMetadata(const std::wstring& path, const std::vector<TagEntry>& tags);
    static bool StripAudioMetadata(const std::wstring& path);

    // Generic file properties via Windows Shell IPropertyStore
    static std::vector<TagEntry> ReadShellProperties(const std::wstring& path);
    static bool StripShellProperties(const std::wstring& path);
    
    // Strip NTFS Alternate Data Streams
    static bool StripAlternateDataStreams(const std::wstring& path);

    // File type detection
    static bool IsImageFile(const std::wstring& ext);
    static bool IsAudioFile(const std::wstring& ext);
};
