#include "Controller.h"

int main() {
    Library library;
    LibraryView view;
    LibraryController controller(library, view);
    controller.run();
}
