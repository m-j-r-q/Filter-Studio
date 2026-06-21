#include "FlipVertical.h"


using namespace std;

void FlipVertical::apply(Image& img) {
    int width = img.get_width();
    int height = img.get_height();

    for (int i = 0; i < height/2; i++) {
        for (int j = 0; j < width; j++) {
            swap(img.at(i, j), img.at(height-i-1, j));
        }   
    }
}

string FlipVertical::getName() const {
    return "Flip Vertical";
}