#include <iostream>

#include "tga.h"

namespace
{

    const tga::Color kColorWhite(255, 255, 255);
    const tga::Color kColorGreen(0, 255, 0);
    const tga::Color kColorRed(0, 0, 255);
    const tga::Color kColorBlue(255, 0, 0);
    const tga::Color kColorYellow(0, 200, 255);

} // namespace

int main(int /*argc*/, char** /*argv*/)
{
    tga::Image img(64, 64);

    int ax = 7, ay = 3;
    int bx = 12, by = 37;
    int cx = 62, cy = 53;

    img.Set(ax, ay, kColorWhite);
    img.Set(bx, by, kColorWhite);
    img.Set(cx, cy, kColorWhite);

    if (img.Save("C:\\Users\\dmytro\\Downloads\\result.tga") != tga::kOk)
    {
        std::cerr << "Failed to save image.\n";
        return 1;
    }
    
    return 0;
}