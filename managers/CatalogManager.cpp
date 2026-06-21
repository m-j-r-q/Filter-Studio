#include "CatalogManager.h"
#include <fstream>
#include <sstream>
#include <iostream>

#include "../filters/Grayscale.h"
#include "../filters/Invert.h"
#include "../filters/Brightness.h"
#include "../filters/BoxBlur.h"
#include "../filters/Contrast.h"
#include "../filters/RedChannel.h"
#include "../filters/GreenChannel.h"
#include "../filters/BlueChannel.h"
#include "../filters/FlipHorizontal.h"
#include "../filters/FlipVertical.h"

using namespace std;


void CatalogManager::load() {
    filters.clear();
    try {
        ifstream file(fileName);
        if (!file.is_open()) {
            cout << "[CatalogManager] catalog.txt not found.\n";
            return;
        }
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string id, name, category, enabledStr;
            getline(ss, id,         '|');
            getline(ss, name,       '|');
            getline(ss, category,   '|');
            getline(ss, enabledStr, '|');
            filters.push_back({id, name, category, enabledStr == "1"});
        }
    } catch (const exception& e) {
        cerr << "[CatalogManager] Load error: " << e.what() << "\n";
    }
}

void CatalogManager::save() const {
    try {
        ofstream file(fileName);
        for (const auto& f : filters)
            file << f.id << "|" << f.name << "|"
                 << f.category << "|" << (f.enabled ? "1" : "0") << "\n";
    } catch (const exception& e) {
        cerr << "[CatalogManager] Save error: " << e.what() << "\n";
    }
}

void CatalogManager::display() const {
    cout << "\nAvailable Filters:\n";
    cout << "--------------------------------------------------------\n";
    for (const auto& f : filters) {
        printf("  %-4s %-22s [%-16s] %s\n",
               f.id.c_str(),
               f.name.c_str(),
               f.category.c_str(),
               f.enabled ? "Enabled" : "Disabled");
    }
    cout << "--------------------------------------------------------\n";
}

void CatalogManager::enable(const string& id) {
    for (auto& f : filters)
        if (f.id == id) { f.enabled = true; break; }
    save();
}

void CatalogManager::disable(const string& id) {
    for (auto& f : filters)
        if (f.id == id) { f.enabled = false; break; }
    save();
}

bool CatalogManager::isEnabled(const string& id) const {
    for (const auto& f : filters)
        if (f.id == id) return f.enabled;
    return false;
}

Filter* CatalogManager::createFilter(const string& id) {

    if (!isEnabled(id)) return nullptr;

    if (id == "1") return new Grayscale();
    if (id == "2") return new Invert();
    if (id == "3") return new Brightness(30);
    if (id == "4") return new BoxBlur();
    if (id == "5") return new Contrast();
    if (id == "6") return new RedChannel();
    if (id == "7") return new GreenChannel();
    if (id == "8") return new BlueChannel();
    if (id == "9") return new FlipHorizontal();
    if (id == "10") return new FlipVertical();

    return nullptr;
}