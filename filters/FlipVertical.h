#ifndef FLIPVERTICAL_H
#define FLIPVERTICAL_H

#include "Filter.h"
#include "../core/Image.h"
#include <string>

class FlipVertical : public Filter{
    public:
        void apply(Image& img);
        std::string getName() const;
};

#endif