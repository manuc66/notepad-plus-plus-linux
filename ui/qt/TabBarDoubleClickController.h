#pragma once

// Decides whether a double-click on the tab bar should open a new tab.
//
// A double-click that immediately follows a tab close (triggered by the
// tab's close button) must not open a new tab: the second press of the
// double-click lands on the now-empty tab bar, which would otherwise be
// mistaken for a "double-click on empty tab bar space" gesture.
class TabBarDoubleClickController {
public:
    void OnMouseButtonPress() {
        _suppressNextDoubleClick = false;
    }

    void OnTabCloseRequested() {
        _suppressNextDoubleClick = true;
    }

    // tabIndex is -1 when the double-click landed on empty tab-bar space.
    // Returns true when a new tab should be opened.
    bool OnDoubleClick(int tabIndex, bool *wasSuppressed) {
        *wasSuppressed = false;
        if (_suppressNextDoubleClick) {
            _suppressNextDoubleClick = false;
            *wasSuppressed = true;
            return false;
        }
        return tabIndex < 0;
    }

private:
    bool _suppressNextDoubleClick = false;
};