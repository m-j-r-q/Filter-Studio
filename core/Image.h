#ifndef IMAGE_H
#define IMAGE_H
#include "Pixel.h"
#include "Saveable.h"

class FilterSession;

class Image:public Saveable {
    private:
        int width;
        int height;
        Pixel** grid; 
    public:
        Image(int height, int width);
        ~Image();
        Image Copy();
        Image(const Image& other);
        Image& operator=(const Image& other);
        int get_width() const;
        int get_height() const;
        Pixel& at(int row, int col);
        const Pixel& at(int row, int col) const;
        bool write_JPG(const std::string& path, int quality=90) const;
        bool write_PNG(const std::string& path) const;
        void displayASCII() const;
        friend class FilterSession;
};

#endif