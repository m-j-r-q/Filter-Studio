#define STB_IMAGE_IMPLEMENTATION
#include "../stb/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../stb/stb_image_write.h"

#include "ImageManager.h"
#include <iostream>

using namespace std;

Image* ImageManager::loadImage(const string& path) {

    int width, height, channels;

    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 3);

    if (!data) {
        cout << "Failed to load image!\n";
        return nullptr;
    }

    Image* img = new Image(height, width);

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {

            int idx = 3 * (i * width + j);

            int r = data[idx];
            int g = data[idx + 1];
            int b = data[idx + 2];

            img->at(i, j).set_color_red(r);
            img->at(i, j).set_color_green(g);
            img->at(i, j).set_color_blue(b);
        }
    }

    stbi_image_free(data);
    cout << "Image loaded: " << width << " x " << height
         << " pixels (" << (width * height) << " pixels total)\n";
    return img;
}

bool ImageManager::savePNG(const Image& img, const string& path) {

    int width = img.get_width();
    int height = img.get_height();
    int channels = 3;

    unsigned char* data = new unsigned char[width * height * channels];

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {

            int idx = 3 * (i * width + j);

            const Pixel& p = img.at(i, j);

            data[idx] = p.get_color_red();
            data[idx + 1] = p.get_color_green();
            data[idx + 2] = p.get_color_blue();
        }
    }

    int success = stbi_write_png( path.c_str(), width, height, channels, data, width * channels );

    delete[] data;

    return success != 0;
}

bool ImageManager::saveJPG(const Image& img, const string& path, int quality) {

    int width = img.get_width();
    int height = img.get_height();
    int channels = 3;

    unsigned char* data = new unsigned char[width * height * channels];

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {

            int idx = 3 * (i * width + j);

            const Pixel& p = img.at(i, j);

            data[idx]     = p.get_color_red();
            data[idx + 1] = p.get_color_green();
            data[idx + 2] = p.get_color_blue();
        }
    }

    int success = stbi_write_jpg( path.c_str(),width,height,channels,data,quality);

    delete[] data;

    return success != 0;
}

Image* ImageManager::generateTestPattern(int width, int height) {
    Image* img = new Image(height, width);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int r = (j * 255) / (width  - 1);
            int g = (i * 255) / (height - 1);
            int b = 128;
            img->at(i, j).set_color_red(r);
            img->at(i, j).set_color_green(g);
            img->at(i, j).set_color_blue(b);
        }
    }
    cout << "Test pattern generated: " << width << " x " << height << "\n";
    return img;
}