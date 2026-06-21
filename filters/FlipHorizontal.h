#ifndef FLIPHORIZONTAL_H
#define FLIPHORIZONTAL_H

#include "Filter.h"
#include "../core/Image.h"
#include <string>

class FlipHorizontal : public Filter{
    public:
        void apply(Image& img);
       std::string getName() const;
};

#endif