#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

struct TabSwitchEntry {
    std::string titleUtf8;
    bool isCurrent;
};

// Builds the ordered list of open tabs shown in the tab-switch menu.
// currentIndex is the active tab index (-1 when there is no tab widget).
std::vector<TabSwitchEntry> BuildTabSwitchEntries(
    int count,
    int currentIndex,
    const std::function<std::string(int)> &titleAt) {
    std::vector<TabSwitchEntry> entries;
    entries.reserve(static_cast<std::size_t>(count));
    for (int index = 0; index < count; ++index) {
        entries.push_back(TabSwitchEntry{titleAt(index), index == currentIndex});
    }
    return entries;
}