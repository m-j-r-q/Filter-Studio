#include "Grayscale.h"

using namespace std;

void Grayscale::apply(Image& img) {
    int width = img.get_width();
    int height = img.get_height();

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            Pixel& p = img.at(i, j);

            int grey = (p.get_color_red() + p.get_color_green() + p.get_color_blue()) / 3;

            p.set_color_red(grey);
            p.set_color_green(grey);
            p.set_color_blue(grey);    
        }   
    }
}

string Grayscale::getName() const {
    return "Grayscale";
}