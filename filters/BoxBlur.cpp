#include "BoxBlur.h"

using namespace std;

void BoxBlur::apply(Image& img) {
    int width = img.get_width();
    int height = img.get_height();

    Image copy = img.Copy();

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {

            int sumR = 0, sumG = 0, sumB = 0;
            int count = 0;

            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {

                    int ni = i + di;
                    int nj = j + dj;

                    if (ni >= 0 && ni < height && nj >= 0 && nj < width) {

                        Pixel& p = copy.at(ni, nj);

                        sumR += p.get_color_red();
                        sumG += p.get_color_green();
                        sumB += p.get_color_blue();

                        count++;
                    }
                }
            }

            Pixel& target = img.at(i, j);

            target.set_color_red(sumR / count);
            target.set_color_green(sumG / count);
            target.set_color_blue(sumB / count);
        }
    }
}

string BoxBlur::getName() const {
    return "Box Blur (3x3)";
}