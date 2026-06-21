#include "RedChannel.h"

using namespace std;

void RedChannel::apply(Image& img) {
    int width = img.get_width();
    int height = img.get_height();

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            Pixel& p = img.at(i, j);
            p.set_color_green(0);
            p.set_color_blue(0);    
        }   
    }
}

string RedChannel::getName() const {
    return "Red Channel";
}