#pragma once

#include <cstdint>
#include <string_view>
#include <span>
#include <vector>

namespace tga
{

enum class ImageType : std::uint8_t
{
    kUncompressedTrueColor = 2,
    // Only uncompressed true color images are supported
};

enum PixelDepth: std::uint8_t
{
    kBgr = 24,
};

struct ImageSpec
{
    std::uint16_t   xOrigin;
    std::uint16_t   yOrigin;
    std::uint16_t   width;
    std::uint16_t   height;
    std::uint8_t    pixelDepth;
    std::uint8_t    descriptor;
};

struct Header
{
    std::uint8_t    idLength;           // Length of the image ID field
    std::uint8_t    _colorMapType;      // Whether a color map is included (unused, color maps are not supported)
    ImageType       imageType;          // Compression and color types (unused, color maps are not supported)
    std::uint8_t    _colorMapSpec[5];   // Describes the color map
    ImageSpec       imageSpec;          // Image dimensions and format
};

enum 
{
    kOk = 0,
    kFileOpenError,
    kUnsupportedFormat,
};

struct Color
{
    std::byte b;
    std::byte g;
    std::byte r;

    Color(int r, int g, int b)
        : b(static_cast<std::byte>(b)),
        g(static_cast<std::byte>(g)),
        r(static_cast<std::byte>(r))
    {
    }
};

class Image
{
public:
    Image();
    Image(int width, int height);
    ~Image() = default;

    Image(const Image&)             = delete;
    Image& operator=(const Image&)  = delete;
    Image(Image&&)                  = delete;
    Image& operator=(Image&&)       = delete;

    int Save(std::string_view path);
    int Load(std::string_view path);

    std::span<const std::byte> GetData() const;
    void SetData(std::span<const std::byte> data);
    void Set(unsigned int x, unsigned int y, const Color& color);

    int GetHeight() const;
    int GetWidth() const;

private:
    Header m_header;
    std::vector<std::byte> m_data;
};

} // namespace tga
