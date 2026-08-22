#include <iostream>
#include <string>
#include <vector>

#include "TabSwitchMenuEntries.h"

namespace {

int failures = 0;

bool ExpectEntry(
    const TabSwitchEntry &entry,
    const std::string &expectedTitle,
    bool expectedCurrent,
    const char *context) {
    if (entry.titleUtf8 == expectedTitle && entry.isCurrent == expectedCurrent) {
        return true;
    }
    ++failures;
    std::cerr << context
              << " expected title=[" << expectedTitle << "] current=" << expectedCurrent
              << " got title=[" << entry.titleUtf8 << "] current=" << entry.isCurrent << "\n";
    return false;
}

}  // namespace

int main() {
    // No tabs: the menu has no tab entries.
    {
        const auto entries = BuildTabSwitchEntries(0, -1, [](int) { return std::string{}; });
        if (!entries.empty()) {
            ++failures;
            std::cerr << "empty case should produce no entries\n";
        }
    }

    // Several tabs with a current index in the middle.
    {
        const auto entries = BuildTabSwitchEntries(
            3, 1, [](int index) { return "tab" + std::to_string(index); });
        if (entries.size() != 3) {
            ++failures;
            std::cerr << "expected 3 entries, got " << entries.size() << "\n";
        } else {
            ExpectEntry(entries[0], "tab0", false, "entry 0");
            ExpectEntry(entries[1], "tab1", true, "entry 1");
            ExpectEntry(entries[2], "tab2", false, "entry 2");
        }
    }

    // Single tab, current.
    {
        const auto entries = BuildTabSwitchEntries(
            1, 0, [](int index) { return "solo" + std::to_string(index); });
        if (entries.size() != 1) {
            ++failures;
            std::cerr << "expected 1 entry, got " << entries.size() << "\n";
        } else {
            ExpectEntry(entries[0], "solo0", true, "single entry");
        }
    }

    // No current index (-1): no entry is marked current.
    {
        const auto entries = BuildTabSwitchEntries(
            2, -1, [](int index) { return "t" + std::to_string(index); });
        if (entries.size() != 2) {
            ++failures;
            std::cerr << "expected 2 entries, got " << entries.size() << "\n";
        } else {
            ExpectEntry(entries[0], "t0", false, "entry 0 no current");
            ExpectEntry(entries[1], "t1", false, "entry 1 no current");
        }
    }

    // Titles are provided through the callback in tab order.
    {
        int callbacks = 0;
        const auto entries = BuildTabSwitchEntries(3, 2, [&](int index) {
            ++callbacks;
            return "title-" + std::to_string(index);
        });
        if (callbacks != 3 || entries.size() != 3) {
            ++failures;
            std::cerr << "expected 3 callbacks and 3 entries, got " << callbacks << "/" << entries.size() << "\n";
        } else if (entries[2].titleUtf8 != "title-2" || !entries[2].isCurrent) {
            ++failures;
            std::cerr << "last entry should be current with title-2\n";
        }
    }

    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }
    return 0;
}