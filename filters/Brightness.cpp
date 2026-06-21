#include "Brightness.h"


using namespace std;

Brightness::Brightness(int v): value(v) {}

void Brightness::apply(Image& img) {
    int width = img.get_width();
    int height = img.get_height();

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            Pixel& p = img.at(i, j);

            p.set_color_red(Pixel::clamp(p.get_color_red()+value));
            p.set_color_green(Pixel::clamp(p.get_color_green()+value));
            p.set_color_blue(Pixel::clamp(p.get_color_blue()+value));    
        }   
    }
}

string Brightness::getName() const {
    return "Brightness ("  + to_string(value) + ")";
}