#include "GreenChannel.h"


using namespace std;

void GreenChannel::apply(Image& img) {
    int width = img.get_width();
    int height = img.get_height();

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            Pixel& p = img.at(i, j);
            p.set_color_red(0);
            p.set_color_blue(0);    
        }   
    }
}

string GreenChannel::getName() const {
    return "Green Channel";
}