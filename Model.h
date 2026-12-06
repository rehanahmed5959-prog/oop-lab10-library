#ifndef MODEL_H
#define MODEL_H

#include <iostream>
#include <string>
#include <utility>

class Item {
protected:
    int id;
    std::string title;
    bool borrowed;

public:
    Item(int i, std::string t) : id(i), title(std::move(t)), borrowed(false) {}
    virtual ~Item() = default;

    int getId() const { return id; }
    std::string getTitle() const { return title; }
    bool isBorrowed() const { return borrowed; }

    bool borrow() {
        if (borrowed) return false;
        borrowed = true;
        return true;
    }

    bool giveBack() {
        if (!borrowed) return false;
        borrowed = false;
        return true;
    }

    virtual std::string type() const = 0;
    virtual int loanDays() const = 0;
    virtual std::string details() const = 0;

    friend std::ostream& operator<<(std::ostream& out, const Item& item) {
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
    std::string author;

public:
    Book(int i, std::string t, std::string a)
        : Item(i, std::move(t)), author(std::move(a)) {}
    std::string type() const override { return "Book"; }
    int loanDays() const override { return 14; }
    std::string details() const override { return "by " + author; }
};

class DVD : public Item {
private:
    int minutes;

public:
    DVD(int i, std::string t, int m) : Item(i, std::move(t)), minutes(m) {}
    std::string type() const override { return "DVD"; }
    int loanDays() const override { return 5; }
    std::string details() const override {
        return "(" + std::to_string(minutes) + " min)";
    }
};

class Library {
private:
    Item* items[20];
    int count;
    int nextId;

public:
    Library() : items{}, count(0), nextId(1) {}

    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    ~Library() {
        for (int i = 0; i < count; ++i) {
            delete items[i];
        }
    }

    int addBook(std::string title, std::string author) {
        if (count >= 20) {
            return -1;
        }
        int id = nextId++;
        items[count++] = new Book(id, std::move(title), std::move(author));
        return id;
    }

    int addDVD(std::string title, int minutes) {
        if (count >= 20) {
            return -1;
        }
        int id = nextId++;
        items[count++] = new DVD(id, std::move(title), minutes);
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