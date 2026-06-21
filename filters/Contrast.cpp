#include "Contrast.h"


using namespace std;

void Contrast::apply(Image& img) {
    int width = img.get_width();
    int height = img.get_height();

    int minVal = 255;
    int maxVal = 0;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            Pixel& p = img.at(i, j);

            int r = p.get_color_red();
            int g = p.get_color_green();
            int b = p.get_color_blue();

            if (r > maxVal) maxVal = r;
            if (r < minVal) minVal = r;

            if (g > maxVal) maxVal = g;
            if (g < minVal) minVal = g;

            if (b > maxVal) maxVal = b;
            if (b < minVal) minVal = b;
        }
    }

    if (maxVal == minVal) return;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            Pixel& p = img.at(i, j);

            int newRed   = (p.get_color_red()   - minVal) * 255 / (maxVal - minVal);
            int newGreen = (p.get_color_green() - minVal) * 255 / (maxVal - minVal);
            int newBlue  = (p.get_color_blue()  - minVal) * 255 / (maxVal - minVal);

            p.set_color_red(Pixel::clamp(newRed));
            p.set_color_green(Pixel::clamp(newGreen));
            p.set_color_blue(Pixel::clamp(newBlue));
        }
    }
}

string Contrast::getName() const {
    return "Contrast";
}