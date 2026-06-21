#ifndef PIXEL_H
#define PIXEL_H
#include <iostream>

class Pixel {
    private:
        int color_red;
        int color_green;
        int color_blue;
    public:
        Pixel();
        Pixel(int red, int green, int blue);

        int get_color_red() const;
        int get_color_blue() const;
        int get_color_green() const;

        void set_color_red(int color);
        void set_color_blue(int color);
        void set_color_green(int color);

        static int clamp(int integer);
        Pixel operator+(int blend) const;
        friend std::ostream& operator<<(std::ostream& os, const Pixel& px);

};

#endif