#ifndef IMAGEMANAGER_H
#define IMAGEMANAGER_H

#include "../core/Image.h"
#include <string>

class ImageManager {
public:
    static Image* loadImage(const std::string& path);
    static bool savePNG(const Image& img, const std::string& path);
    static bool saveJPG(const Image& img, const std::string& path, int quality = 90);
        static Image* generateTestPattern(int width = 64, int height = 32);
};

#endif