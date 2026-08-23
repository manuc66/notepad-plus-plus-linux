#include <iostream>

#include "TabBarDoubleClickController.h"

namespace {

int failures = 0;

void Expect(
    bool condition,
    const char *context,
    bool actualCreate,
    bool actualSuppressed,
    bool expectedCreate,
    bool expectedSuppressed) {
    if (condition) {
        return;
    }
    ++failures;
    std::cerr << context
              << " expected create=" << expectedCreate
              << " suppressed=" << expectedSuppressed
              << " got create=" << actualCreate
              << " suppressed=" << actualSuppressed << "\n";
}

void ExpectCreate(
    TabBarDoubleClickController &controller,
    int tabIndex,
    bool expectedCreate,
    const char *context) {
    bool suppressed = true;
    const bool create = controller.OnDoubleClick(tabIndex, &suppressed);
    Expect(create == expectedCreate && !suppressed, context, create, suppressed, expectedCreate, false);
}

void ExpectSuppressed(
    TabBarDoubleClickController &controller,
    int tabIndex,
    const char *context) {
    bool suppressed = false;
    const bool create = controller.OnDoubleClick(tabIndex, &suppressed);
    Expect(!create && suppressed, context, create, suppressed, false, true);
}

}  // namespace

int main() {
    // Double-click on empty tab-bar space opens a new tab.
    {
        TabBarDoubleClickController controller;
        ExpectCreate(controller, -1, true, "empty space double-click");
    }

    // Double-click on an existing tab does not open a new tab.
    {
        TabBarDoubleClickController controller;
        ExpectCreate(controller, 0, false, "on-tab double-click");
        ExpectCreate(controller, 3, false, "on-tab double-click #2");
    }

    // A single mouse press clears any pending suppression.
    {
        TabBarDoubleClickController controller;
        controller.OnTabCloseRequested();
        controller.OnMouseButtonPress();
        ExpectCreate(controller, -1, true, "press clears suppression");
    }

    // A double-click that follows a tab close is suppressed, so no new tab
    // is opened even when it lands on empty tab-bar space.
    {
        TabBarDoubleClickController controller;
        controller.OnTabCloseRequested();
        ExpectSuppressed(controller, -1, "double-click after close on empty space");
    }

    // The suppression also consumes a double-click that lands over a tab.
    {
        TabBarDoubleClickController controller;
        controller.OnTabCloseRequested();
        ExpectSuppressed(controller, 0, "double-click after close on a tab");
    }

    // Suppression is consumed by the first double-click, then a press
    // restores normal behaviour.
    {
        TabBarDoubleClickController controller;
        controller.OnTabCloseRequested();
        ExpectSuppressed(controller, -1, "first double-click after close");
        controller.OnMouseButtonPress();
        ExpectCreate(controller, -1, true, "new gesture after suppression");
    }

    // Repeated double-clicks over tabs stay inert.
    {
        TabBarDoubleClickController controller;
        ExpectCreate(controller, 2, false, "repeated on-tab double-click #1");
        ExpectCreate(controller, 2, false, "repeated on-tab double-click #2");
    }

    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }
    return 0;
}