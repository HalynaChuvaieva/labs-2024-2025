#include "CImg.h"
#include <iostream>

using namespace cimg_library;

int main()
{
    CImg<unsigned char> image("C:\\Users\\Lenovo\\Desktop\\picture.jpg");
    std::cout << "Size: " << image.width() << "x" << image.height() << std::endl;

    int width = image.width();
    int height = image.height();
    int depth = image.depth();

    CImg<unsigned char> rotated_image(height, width, depth, image.spectrum(), 0);
    cimg_forXY(image, x, y)
    {
        for (int c = 0; c < image.spectrum(); ++c)
        {
            rotated_image(y, width - x - 1, 0, c) = image(x, y, 0, c);
        }
    }

    rotated_image.save("new_picture.jpg");
    std::cout << "Rotated image is saved as new_picture.jpg" << std::endl;

    return 0;
}