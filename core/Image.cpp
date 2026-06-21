#include "Image.h"
#include "../stb/stb_image_write.h"
#include <iostream>
using namespace std;

Image::Image(int height, int width): width(width), height(height), grid(nullptr) {
    grid = new Pixel*[height];
    for (int i = 0; i< height; i++) {
        grid[i] = new Pixel[width];
    }
}

Image::~Image() {
    if (grid) {
    for (int i = 0; i < height; i++) {
        delete[] grid[i];
    }
    delete[] grid;
    grid = nullptr;
    }
}

Image::Image(const Image& other) : width(other.width), height(other.height), grid(nullptr) {
    grid = new Pixel*[height];
    for (int i = 0; i < height; i++) {
        grid[i] = new Pixel[width];
        for (int j = 0; j < width; j++)
            grid[i][j] = other.grid[i][j];
    }
}

Image& Image::operator=(const Image& other) {
    if (this == &other) return *this;

    if (grid) {
        for (int i = 0; i < height; i++)
            delete[] grid[i];
        delete[] grid;
    }

    width = other.width;
    height = other.height;

    grid = new Pixel*[height];
    for (int i = 0; i < height; i++) {
        grid[i] = new Pixel[width];
        for (int j = 0; j < width; j++) {
            grid[i][j] = other.grid[i][j];
        }
    }

    return *this;
}

Image Image::Copy() {
    return Image(*this);
}

int Image::get_width() const {
    return width;
}
int Image::get_height() const {
    return height;
}

Pixel& Image::at(int row, int col) {
    return grid[row][col];
}

const Pixel& Image::at(int row, int col) const {
    return grid[row][col];
}

void Image::displayASCII() const {
    const int MAX_W = 80;
    const int MAX_H = 40;

    int stepX = max(1, width / MAX_W);
    int stepY = max(1, height/ MAX_H);

    int previewW = width  / stepX;
    int previewH = height / stepY;

    cout << "=== ASCII Preview (" << width << " x " << height
         << " | showing " << previewW << " x " << previewH << ") ===\n";

    for (int i = 0; i < height; i += stepY) {
        for (int j = 0; j < width; j += stepX) {
            cout << grid[i][j];
        }
        cout << "\n";
    }

    cout << "Image size: " << width << " x " << height<< " | Total pixels: " << (width * height) << "\n";
}

bool Image::write_PNG(const string& path) const{
    if (!grid) {
        return false;
    }

    int channels = 3;
    int size = width * height *channels;

    unsigned char* data = new unsigned char[size];

    for (int i = 0; i < height; i++) {
        for (int j=0; j< width; j++) {
            int x = 3*(i*width+j);

            data[x] = grid[i][j].get_color_red();
            data[x+1] = grid[i][j].get_color_green();
            data[x+2] = grid[i][j].get_color_blue();
        }
    }

    int write = stbi_write_png(path.c_str(), width, height, channels, data, width*channels);

    delete[] data;

    if (write == 0) {
        return false;
    }
    else {
        return true;
    }
}

bool Image::write_JPG(const string& path, int quality) const {
    if (!grid) {
        return false;
    }

    int channels = 3;
    int size = width * height *channels;

    unsigned char* data = new unsigned char[size];

    for (int i = 0; i < height; i++) {
        for (int j=0; j< width; j++) {
            int x = 3*(i*width+j);

            data[x] = grid[i][j].get_color_red();
            data[x+1] = grid[i][j].get_color_green();
            data[x+2] = grid[i][j].get_color_blue();
        }
    }

    int write = stbi_write_jpg(path.c_str(), width, height, channels, data, quality);

    delete[] data;

    if (write == 0) {
        return false;
    }
    else {
        return true;
    }
}