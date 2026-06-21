#ifndef BRIGHTNESS_H
#define BRIGHTNESS_H

#include "Filter.h"
#include "../core/Image.h"
#include <string>

class Brightness : public Filter{
    private:
        int value;
    public:
        Brightness(int v);
        void apply(Image& img);
        std::string getName() const;
};

#endif