#ifndef CONTRAST_H
#define CONTRAST_H

#include "Filter.h"
#include "../core/Image.h"
#include <string>

class Contrast : public Filter{
    public:
        void apply(Image& img);
        std::string getName() const;
};

#endif