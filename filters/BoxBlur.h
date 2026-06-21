#ifndef BOXBLUR_H
#define BOXBLUR_H

#include "Filter.h"
#include "../core/Image.h"
#include <string>

class BoxBlur : public Filter{
    public:
        void apply(Image& img);
        std::string getName() const;
};

#endif