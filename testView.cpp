#include "Model.h"
#include "View.h"
#include "Controller.h"

int main() {
    Library emptyLib;
    LibraryView view;
    LibraryController controller(emptyLib, view);

    view.showAll(emptyLib);
    view.showSuccess("View initialized cleanly");
    view.showError("Sample warning message");

    return 0;
}