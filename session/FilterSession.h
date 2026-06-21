#ifndef FILTERSESSION_H
#define FILTERSESSION_H

#include <vector>
#include <string>
#include <iostream>

#include "../filters/Filter.h"
#include "../core/Image.h"

class FilterSession {
private:
    std::vector<Filter*> pipeline;
    Image* image;

public:
    FilterSession();
    ~FilterSession();

    FilterSession(const FilterSession&) = delete;
    FilterSession& operator=(const FilterSession&) = delete;

    void setImage(Image* img);

    FilterSession& addFilter(Filter* filter);

    void applyAll();

    void clear();

    std::string getPipelineString() const;
    int getPipelineSize()   const;
};


#endif