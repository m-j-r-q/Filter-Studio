#ifndef GRAYSCALE_H
#define GRAYSCALE_H

#include "Filter.h"
#include "../core/Image.h"
#include <string>

class Grayscale : public Filter{
    public:
        void apply(Image& img);
        std::string getName() const;
};

#endif