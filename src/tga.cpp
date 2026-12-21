#include "tga.h"

#include <cassert>
#include <cstdio>
#include <fstream>

namespace
{

struct ImageDesc
{
    std::uint8_t    alphaBits;
    bool            rightToLeft;
    bool            topToBottom;
};

ImageDesc parseImageDesc(std::uint8_t data)
{
    return ImageDesc
    {
        .alphaBits      = static_cast<std::uint8_t>(data & 0x0F),
        .rightToLeft    = (data & 0x10) != 0,
        .topToBottom    = (data & 0x20) != 0,
    };
}

} // namespace

namespace tga
{

Image::Image(int width, int height)
    : m_header(
        Header{
            .idLength = 0,
            ._colorMapType = 0,
            .imageType = ImageType::kUncompressedTrueColor,
            ._colorMapSpec = {},
            .imageSpec = {
                .xOrigin = 0,
                .yOrigin = 0,
                .width = static_cast<std::uint16_t>(width),
                .height = static_cast<std::uint16_t>(height),
                .pixelDepth = PixelDepth::kBgr,
                .descriptor = 0,
            },
        }
    )
{
    if (width > 0 && height > 0)
    {
        m_data.assign(width * height * (PixelDepth::kBgr / 8), std::byte{ 0 });
    }
}

Image::Image()
    :Image(0, 0)
{

}

int Image::Save(std::string_view path) 
{
    std::ofstream file(path.data(), std::ios::binary | std::ios::trunc);
    if (!file)
    {
        return kFileOpenError;
    }

    file.write(reinterpret_cast<const char*>(&m_header), 
        static_cast<std::streamsize>(sizeof(m_header)));
    file.write(reinterpret_cast<const char*>(m_data.data()),
        static_cast<std::streamsize>(m_data.size()));

    return kOk;
}

int Image::Load(std::string_view path)
{
    std::ifstream file(path.data(), std::ios::binary);
    if (!file)
    {
        return kFileOpenError;
    }

    Header header{};
    file.read(reinterpret_cast<char*>(&header),
        static_cast<std::streamsize>(sizeof(header)));

    if (header._colorMapType != 0)
    {
        return kUnsupportedFormat;
    }

    if (header.imageType != ImageType::kUncompressedTrueColor)
    {
        return kUnsupportedFormat;
    }

    ImageDesc imageDesc = parseImageDesc(header.imageSpec.descriptor);

    if (imageDesc.rightToLeft || imageDesc.topToBottom)
    {
        return kUnsupportedFormat;
    }

    if (header.imageSpec.pixelDepth != PixelDepth::kBgr)
    {
        return kUnsupportedFormat;
    }

    m_header.imageSpec.width    = header.imageSpec.width;
    m_header.imageSpec.height   = header.imageSpec.height;

    file.seekg(header.idLength, std::ios::cur);

    auto dataSize  = static_cast<size_t>(
        header.imageSpec.width * header.imageSpec.height * (header.imageSpec.pixelDepth / 8)
    );
    m_data.resize(dataSize);

    file.read(reinterpret_cast<char*>(m_data.data()),
        static_cast<std::streamsize>(dataSize));

    return kOk;
}

std::span<const std::byte> Image::GetData() const
{
    return m_data;
}

void Image::SetData(std::span<const std::byte> data) 
{
    m_data.assign(data.begin(), data.end());
}

// 1 2 3 4 5 - 0
// 6 7 9 9 10 - 1

void Image::Set(unsigned int x, unsigned int y, const Color& color)
{
    assert(x < GetWidth() && y < GetHeight());

    const std::size_t i = (static_cast<std::size_t>(y) * GetWidth() + x) * 3;

    m_data[i] = color.b;
    m_data[i + 1] = color.g;
    m_data[i + 2] = color.r;
}

int Image::GetHeight() const
{
    return static_cast<int>(m_header.imageSpec.height);
}

int Image::GetWidth() const
{
    return static_cast<int>(m_header.imageSpec.width);
}

} // namespace tga
