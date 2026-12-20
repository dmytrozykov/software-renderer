#include "tga.h"

#include <cassert>
#include <cstdio>
#include <stdexcept>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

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

Image::Image()
    : m_header(
        Header{
            .idLength = 0,
            ._colorMapType = 0,
            .imageType = ImageType::kUncompressedTrueColor,
            ._colorMapSpec = {},
            .imageSpec = {
                .xOrigin = 0,
                .yOrigin = 0,
                .width = 0,
                .height = 0,
                .pixelDepth = PixelDepth::kBgr,
                .descriptor = 0,
            },
        }
    )
{

}

void Image::Save(std::string_view path) 
{
    int fd{-1};

    if ((fd = open(path.data(), O_RDWR | O_CREAT, S_IRUSR | S_IWUSR)) == -1)
    {
        throw std::runtime_error("File cannot be opened");
    }

    write(fd, &m_header, sizeof(Header));
    write(fd, m_data.data(), m_data.size());
}

void Image::Load(std::string_view path)
{
    int fd{-1};

    if ((fd = open(path.data(), O_RDONLY)) == -1)
    {
        throw std::runtime_error("File cannot be opened");
    }

    Header header{};
    read(fd, &header, sizeof(Header));

    if (header._colorMapType != 0)
    {
        throw std::runtime_error("Color maps are not supported");
    }

    if (header.imageType != ImageType::kUncompressedTrueColor)
    {
        throw std::runtime_error("Only uncompressed true color images are supported");
    }

    ImageDesc imageDesc = parseImageDesc(header.imageSpec.descriptor);

    if (imageDesc.rightToLeft || imageDesc.topToBottom)
    {
        throw std::runtime_error("Only images with bottom-left origins are supported");
    }

    if (header.imageSpec.pixelDepth != PixelDepth::kBgr)
    {
        throw std::runtime_error("Only BGR images are supported");
    }

    m_header.imageSpec.width    = header.imageSpec.width;
    m_header.imageSpec.height   = header.imageSpec.height;

    lseek(fd, header.idLength, SEEK_CUR);

    auto dataSize  = static_cast<size_t>(
        header.imageSpec.width * header.imageSpec.height * (header.imageSpec.pixelDepth / 8)
    );
    m_data.resize(dataSize);

    ssize_t r = read(fd, m_data.data(), dataSize);
    if (static_cast<size_t>(r) != dataSize)
    {
        throw std::runtime_error("Failed to read file data");
    }
}

std::span<const std::byte> Image::GetData() const
{
    return m_data;
}

void Image::SetData(std::span<const std::byte> data) 
{
    m_data.assign(data.begin(), data.end());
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
