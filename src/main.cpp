#include <iostream>

#include "tga.h"

namespace
{

const std::string kImagePath{"utc24.tga"};

} // namespace

int main(int /*argc*/, char** /*argv*/)
{
    tga::Image img;

    try
    {
        img.Load(kImagePath);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return -1;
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

    img.Save("stripes.tga");
    
    return 0;
}