#ifndef FILTER_H
#define FILTER_H

#include "../core/Image.h"
#include "../core/Pixel.h"
#include <string>

class Filter {
    public:
        virtual void apply(Image& img) = 0;
        virtual std::string getName() const = 0;
        virtual ~Filter() {}
};

#endif 