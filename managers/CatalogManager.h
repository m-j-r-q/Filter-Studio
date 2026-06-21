#ifndef CATALOGMANAGER_H
#define CATALOGMANAGER_H

#include <vector>
#include <string>
#include "../filters/Filter.h"

struct FilterInfo {
    std::string id;
    std::string name;
    std::string category;
    bool enabled;
};

class CatalogManager {
private:
    std::vector<FilterInfo> filters;
    const std::string fileName = "data/catalog.txt";

public:
    void load();
    void save() const;

    void display() const;

    void enable(const std::string& id);
    void disable(const std::string& id);

    bool isEnabled(const std::string& id) const;

    Filter* createFilter(const std::string& id);
};

#endif