#include "CustomerUser.h"
#include <iostream>
#include <ctime>
using namespace std;


CustomerUser::CustomerUser(const string& cnic, const string& fullName, CatalogManager& cat, SessionManager& sm) : User(cnic), fullName(fullName), cat(cat), sm(sm) {}

void CustomerUser::menu() {
    int choice;
    do {
        int sessions = sm.countUserSessions(getCNIC());

        cout << "\n+------------------------------------------+\n";
        printf(  "|  Welcome, %-31s|\n", fullName.c_str());
        printf(  "|  Sessions completed: %-20d|\n", sessions);
        cout <<  "+------------------------------------------+\n";
        cout <<  "|  1. Browse Filter Catalog                |\n";
        cout <<  "|  2. Load Image & Apply Filters           |\n";
        cout <<  "|  3. View My Session History              |\n";
        cout <<  "|  4. Logout                               |\n";
        cout <<  "+------------------------------------------+\n";
        cout << "Choice: ";
        cin >> choice;

        if      (choice == 1) { cat.load(); cat.display(); }
        else if (choice == 2) runFilterSession();
        else if (choice == 3) sm.showUserSessions(getCNIC());

    } while (choice != 4);
}

void CustomerUser::runFilterSession() {

    cout << "\n=== Load Image ===\n";
    cout << "1. Load from JPG/PNG file\n";
    cout << "2. Generate test pattern (no image file needed)\n";
    cout << "Choice: ";
    int loadChoice; cin >> loadChoice;

    Image* img = nullptr;

    if (loadChoice == 1) {
        cout << "Enter path to image file: ";
        string path; cin >> path;
        img = ImageManager::loadImage(path);
        if (!img) {
            cout << "Failed to load image. Returning to menu.\n";
            return;
        }
    } else {
        img = ImageManager::generateTestPattern(64, 32);
    }

    img->displayASCII();
    cout << "Image ready. Now build your filter pipeline.\n";

    FilterSession session;
    session.setImage(img);

    cat.load();

    string id;
    cout << "\n=== Build Filter Pipeline ===\n";
    cout << "Current pipeline: (empty)\n";
    cat.display();

    do {
        cout << "\nEnter filter ID to add (0 to finish): ";
        cin >> id;
        if (id == "0") break;

        Filter* f = cat.createFilter(id);
        if (f) {
            session.addFilter(f);
            cout << "Added: " << f->getName() << "\n";
            cout << "Pipeline: [ " << session.getPipelineString() << " ]\n";
        } else {
            cout << "Invalid or disabled filter ID.\n";
        }
    } while (true);

    if (session.getPipelineSize() == 0) {
        cout << "No filters selected. Cancelling.\n";
        delete img;
        return;
    }

    cout << "Pipeline finalised. " << session.getPipelineSize()
         << " filter(s) ready to apply.\n";

    session.applyAll();

    cout << "\nPipeline complete.\nSave result? (y/n): ";
    char yn; cin >> yn;
    if (yn == 'y' || yn == 'Y') {
        time_t now = time(nullptr);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y%m%d_%H%M%S", localtime(&now));
        string outFile = getCNIC() + "_" + string(buf) + ".png";

        cout << "Saving as PNG to: " << outFile << "\n";
        if (ImageManager::savePNG(*img, outFile))
            cout << "Image saved successfully.\n";
        else
            cout << "Error saving image.\n";

        sm.logSession(getCNIC(), session.getPipelineString(), outFile);
        cout << "Session recorded in sessions.txt.\n";
        cout << "Open the file in any image viewer to see your result.\n";
    }

    delete img;
}