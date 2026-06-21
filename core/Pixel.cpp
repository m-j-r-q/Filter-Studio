#include "Pixel.h"
using namespace std;

Pixel::Pixel(){
    color_red = 0;
    color_blue = 0;
    color_green = 0;
}

Pixel::Pixel(int red, int green, int blue) : color_red(red), color_green(green), color_blue(blue){}

int Pixel::get_color_red() const{
    return color_red;
}
int Pixel::get_color_blue() const{
    return color_blue;
}
int Pixel::get_color_green() const{
    return color_green;
}

void Pixel::set_color_red(int color) {
    color_red = clamp(color);
}

void Pixel::set_color_blue(int color) {
    color_blue = clamp(color);
}

void Pixel::set_color_green(int color) {
    color_green = clamp(color);
}

int Pixel::clamp(int integer) {
    if (integer < 0) {
        return 0;
    }
    else if (integer> 255) {
        return 255;
    }
    else {
        return integer;
    }
}

Pixel Pixel::operator+(int blend) const{
    return Pixel(clamp(color_red+blend), 
    clamp(color_green+blend),
    clamp(color_blue+blend));
}


ostream& operator<<(ostream& os, const Pixel& px) {
    float brightness = (px.get_color_blue()+px.get_color_green()+px.get_color_red())/3.0;
    const char scale[] = " .:-=+*#@";
    int index = (brightness/255.0)*8;
    if (index < 0) index = 0;
    if (index > 8) index = 8;
    os << scale[index];
    return os;
}