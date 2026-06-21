#ifndef SAVEABLE_H
#define SAVEABLE_H
#include <string>

class Saveable {
public:
    virtual bool write_PNG(const std::string& path) const = 0;
    virtual bool write_JPG(const std::string& path, int quality = 90) const = 0;
    virtual ~Saveable() {}
};

#endif
