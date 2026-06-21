#include "Invert.h"


using namespace std;

void Invert::apply(Image& img) {
    int width = img.get_width();
    int height = img.get_height();

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            Pixel& p = img.at(i, j);

            p.set_color_red(255-p.get_color_red());
            p.set_color_green(255-p.get_color_green());
            p.set_color_blue(255-p.get_color_blue());    
        }   
    }
}

string Invert::getName() const {
    return "Invert/Negative";
}