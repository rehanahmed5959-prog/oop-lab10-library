#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <string>
#include "Model.h"
#include "View.h"
using namespace std;

class LibraryController {
private:
    Library& library;
    LibraryView& view;

    void addBook() {
        string title = view.askText("Title: ");
        string author = view.askText("Author: ");
        int id = library.addBook(title, author);
        if (id == -1) {
            view.showError("Library is full");
        } else {
            view.showSuccess("Book added with id " + to_string(id));
        }
    }

    void addDVD() {
        string title = view.askText("Title: ");
        int minutes = view.askNumber("Minutes: ");
        int id = library.addDVD(title, minutes);
        if (id == -1) {
            view.showError("Library is full");
        } else {
            view.showSuccess("DVD added with id " + to_string(id));
        }
    }

    void borrow() {
        int id = view.askNumber("Item id: ");
        Item* item = library.findById(id);
        if (item == nullptr) {
            view.showError("No item with id " + to_string(id));
            return;
        }
        if (library.borrowItem(id)) {
            view.showSuccess("Borrowed " + item->getTitle() + ". Return within " + to_string(item->loanDays()) + " days");
        } else {
            view.showError(item->getTitle() + " is already borrowed");
        }
    }

    void giveBack() {
        int id = view.askNumber("Item id: ");
        Item* item = library.findById(id);
        if (item == nullptr) {
            view.showError("No item with id " + to_string(id));
            return;
        }
        if (library.returnItem(id)) {
            view.showSuccess("Returned " + item->getTitle());
        } else {
            view.showError(item->getTitle() + " was not borrowed");
        }
    }

public:
    LibraryController(Library& lib, LibraryView& v) : library(lib), view(v) {}

    void run() {
        while (true) {
            view.showMenu();
            int choice = view.askNumber("Choice: ");

            if (choice == 1) {
                addBook();
            } else if (choice == 2) {
                addDVD();
            } else if (choice == 3) {
                view.showAll(library);
            } else if (choice == 4) {
                borrow();
            } else if (choice == 5) {
                giveBack();
            } else if (choice == 0) {
                view.showSuccess("Goodbye");
                break;
            } else {
                view.showError("Invalid choice");
            }
        }
    }
};

#endif