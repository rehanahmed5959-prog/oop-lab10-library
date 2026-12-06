#ifndef VIEW_H
#define VIEW_H

#include <iostream>
#include <string>
#include "Model.h"
using namespace std;

class LibraryView {
public:
    void showMenu() const {
        cout << "1.Add book 2.Add DVD 3.Show all 4.Borrow 5.Return 0.Exit" << endl;
    }

    string askText(const string& prompt) const {
        cout << prompt;
        string input;
        getline(cin >> ws, input);
        return input;
    }

    int askNumber(const string& prompt) const {
        cout << prompt;
        int value;
        cin >> value;
        return value;
    }

    void showAll(const Library& lib) const {
        if (lib.size() == 0) {
            cout << "Library is empty" << endl;
            return;
        }
        for (int i = 0; i < lib.size(); ++i) {
            cout << lib.getItem(i) << endl;
        }
    }

    void showSuccess(const string& msg) const {
        // Change "[OK] " to ">> Done: " in Step 6 (branch new-look)
        cout << "[OK] " << msg << endl;
    }

    void showError(const string& msg) const {
        cout << "[!] " << msg << endl;
    }
};

#endif