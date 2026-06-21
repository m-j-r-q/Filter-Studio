#ifndef REDCHANNEL_H
#define REDCHANNEL_H

#include "Filter.h"
#include "../core/Image.h"
#include <string>

class RedChannel : public Filter{
    public:
        void apply(Image& img);
        std::string getName() const;
};

#endif