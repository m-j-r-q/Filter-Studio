#ifndef GREENCHANNEL_H
#define GREENCHANNEL_H

#include "Filter.h"
#include "../core/Image.h"
#include <string>

class GreenChannel : public Filter{
    public:
        void apply(Image& img);
        std::string getName() const;
};

#endif