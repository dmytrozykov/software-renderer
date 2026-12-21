#include <iostream>

#include "tga.h"

namespace
{

const std::string kImagePath{ "C:\\Users\\dmytro\\Downloads\\utc24.tga" };

} // namespace

int main(int /*argc*/, char** /*argv*/)
{
    tga::Image img;

    if (img.Load(kImagePath) != tga::kOk)
    {
        std::cerr << "Failed to load image.\n";
        return 1;
    }

    std::cout << "Width: " << img.GetWidth() << "\nHeight: " << img.GetHeight() << '\n';

    std::span<const std::byte> data = img.GetData();
    std::vector<std::byte> pixels(data.begin(), data.end());

    for (size_t i{0}; i + 2 < pixels.size(); i += 3)
    {
        if (i % 2 == 0) {
            pixels[i] = std::byte{255};
            pixels[i + 1] = std::byte{0};
            pixels[i + 2] = std::byte{0};
        }
    }

    img.SetData(pixels);

    if (img.Save("C:\\Users\\dmytro\\Downloads\\utc24_mod.tga") != tga::kOk)
    {
        std::cerr << "Failed to save image.\n";
        return 1;
    }
    
    return 0;
}