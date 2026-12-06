# OOP Lab 10: Library System

## Group information

- Group: OOP Lab 10 Group
- Members: Add each group member's name and student ID.

## Project

A console-based library system for adding books and DVDs, listing items, and
borrowing and returning them.

## MVC structure

- **Model (`Model.h`)**: `Item` is an abstract base class, with `Book` and
  `DVD` providing their own type, loan period, and details. `Library` owns up
  to 20 dynamically allocated items and provides the library operations.
  This layer demonstrates abstraction, inheritance, polymorphism,
  encapsulation, and composition/ownership.
- **View (`View.h`)**: `LibraryView` handles console input and output,
  including the menu, item listing, prompts, and success/error messages. It
  keeps presentation separate from library rules.
- **Controller (`Controller.h`)**: `LibraryController` connects the view and
  model. It handles menu choices and performs add, borrow, and return actions.
  It demonstrates separation of responsibilities and composition through
  references to the model and view.
- **Entry point (`main.cpp`)**: constructs the model, view, and controller,
  then starts the application.

## Standalone tests

Build and run the test programs with a C++17 compiler:

```powershell
g++ -std=c++17 -Wall -Wextra testModel.cpp -o testModel.exe
.\testModel.exe
g++ -std=c++17 -Wall -Wextra testView.cpp -o testView.exe
.\testView.exe
```