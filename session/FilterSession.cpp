#include "FilterSession.h"
using namespace std;


FilterSession::FilterSession() {
    image = nullptr;
}

FilterSession::~FilterSession() {
    clear();
}

void FilterSession::setImage(Image* img) {
    image = img;
}

FilterSession& FilterSession::addFilter(Filter* filter) {
    pipeline.push_back(filter);
    return *this;
}

void FilterSession::applyAll() {
    if (!image) {
        cout << "No image set!\n";
        return;
    }

    int total = (int)pipeline.size();
    for (int i = 0; i < total; i++) {
        cout << "\nApplying filter " << (i + 1) << "/" << total
             << ": " << pipeline[i]->getName() << " ...\n";

        pipeline[i]->apply(*image);

        image->displayASCII();
    }
    cout << "\nAll " << total << " filter(s) applied.\n";
}

void FilterSession::clear() {
    for (size_t i = 0; i < pipeline.size(); i++) {
        delete pipeline[i];
    }
    pipeline.clear();
}

string FilterSession::getPipelineString() const {
    string result;
    for (size_t i = 0; i < pipeline.size(); i++) {
        result += pipeline[i]->getName();
        if (i != pipeline.size() - 1) result += ">";
    }
    return result;
}

int FilterSession::getPipelineSize() const {
    return (int)pipeline.size();
}

