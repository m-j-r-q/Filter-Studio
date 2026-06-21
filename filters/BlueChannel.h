#ifndef BLUECHANNEL_H
#define BLUECHANNEL_H

#include "Filter.h"
#include "../core/Image.h"
#include <string>

class BlueChannel : public Filter{
    public:
        void apply(Image& img);
        std::string getName() const;
};

#endif