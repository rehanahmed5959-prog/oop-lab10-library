#ifndef MODEL_H
#define MODEL_H

#include <iostream>
#include <string>
using namespace std;

// ===== MODEL: Member A completes every TODO. No cin/cout here, except in operator<<. =====

class Item { // abstract base class
protected:
    int id;
    string title;
    bool borrowed;

public:
    Item(int i, string t) { id = i; title = t; borrowed = false; }
    virtual ~Item() {}

    int getId() const { return id; }
    string getTitle() const { return title; }
    bool isBorrowed() const { return borrowed; }

    bool borrow() {
        if (borrowed) {
            return false;
        }
        borrowed = true;
        return true;
    }

    bool giveBack() {
        if (!borrowed) {
            return false;
        }
        borrowed = false;
        return true;
    }

    virtual string type() const = 0; // "Book" or "DVD"
    virtual int loanDays() const = 0; // Book: 14, DVD: 3 (5 in Step 6 branch dvd-loan)
    virtual string details() const = 0; // Book: "by <author>", DVD: "(<minutes> min)"

    // prints: [1] Book: OOP Made Easy by S. Malik - Available
    friend ostream& operator<<(ostream& out, const Item& item) {
        out << "[" << item.id << "] "
            << item.type() << ": "
            << item.title << " "
            << item.details() << " - "
            << (item.borrowed ? "Borrowed" : "Available");
        return out;
    }
};

class Book : public Item {
private:
    string author;

public:
    Book(int i, string t, string a) : Item(i, t) { author = a; }
    string type() const override { return "Book"; }
    int loanDays() const override { return 14; }
    string details() const override { return "by " + author; }
};

class DVD : public Item {
private:
    int minutes;

public:
    DVD(int i, string t, int m) : Item(i, t) { minutes = m; }
    string type() const override { return "DVD"; }
    int loanDays() const override { return 3; } // Change to 5 in Step 6 (branch dvd-loan)
    string details() const override { return "(" + to_string(minutes) + " min)"; }
};

class Library {
private:
    Item* items[20]; // each item is created with new and owned by the library
    int count;
    int nextId; // ids start from 1

public:
    Library() {
        count = 0;
        nextId = 1;
        for (int i = 0; i < 20; ++i) {
            items[i] = nullptr;
        }
    }

    ~Library() {
        for (int i = 0; i < count; ++i) {
            delete items[i];
            items[i] = nullptr;
        }
    }

    int addBook(string title, string author) {
        if (count >= 20) {
            return -1;
        }
        int id = nextId++;
        items[count++] = new Book(id, title, author);
        return id;
    }

    int addDVD(string title, int minutes) {
        if (count >= 20) {
            return -1;
        }
        int id = nextId++;
        items[count++] = new DVD(id, title, minutes);
        return id;
    }

    Item* findById(int id) {
        for (int i = 0; i < count; ++i) {
            if (items[i] != nullptr && items[i]->getId() == id) {
                return items[i];
            }
        }
        return nullptr;
    }

    bool borrowItem(int id) {
        Item* item = findById(id);
        if (item == nullptr) {
            return false;
        }
        return item->borrow();
    }

    bool returnItem(int id) {
        Item* item = findById(id);
        if (item == nullptr) {
            return false;
        }
        return item->giveBack();
    }

    int size() const { return count; }
    const Item& getItem(int i) const { return *items[i]; }
};

#endif