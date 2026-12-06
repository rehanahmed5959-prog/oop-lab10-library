#include <iostream>
#include "Model.h"
using namespace std;

int main() {
    Library lib;
    lib.addBook("OOP Made Easy", "S. Malik");
    lib.addDVD("Space Journey", 120);

    cout << lib.getItem(0) << endl;
    cout << lib.getItem(1) << endl;

    cout << "Borrow book: " << lib.borrowItem(1) << endl;
    cout << "Borrow book again: " << lib.borrowItem(1) << endl;
    cout << "Return DVD (not borrowed): " << lib.returnItem(2) << endl;

    Item* missing = lib.findById(99);
    if (missing == nullptr) {
        cout << "Find id 99: not found" << endl;
    }

    Item* dvd = lib.findById(2);
    if (dvd != nullptr) {
        cout << dvd->getTitle() << " can be kept for " << dvd->loanDays() << " days" << endl;
    }

    cout << lib.getItem(0) << endl;
    return 0;
}