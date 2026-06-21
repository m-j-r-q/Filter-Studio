#include "FlipHorizontal.h"


using namespace std;

void FlipHorizontal::apply(Image& img) {
    int width = img.get_width();
    int height = img.get_height();

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width/2; j++) {
            swap(img.at(i, j), img.at(i, width - j - 1));
        }   
    }
}

string FlipHorizontal::getName() const {
    return "Flip Horizontal";
}