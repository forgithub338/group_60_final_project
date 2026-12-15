#include "Inventory.h"
#include "ItemDB.h"
#include <iterator>

void Inventory::add(const std::string& itemId, int count) {
    if (count <= 0) return;
    items[itemId] += count;
}

bool Inventory::remove(const std::string& itemId, int count) {
    if (count <= 0) return true;
    auto it = items.find(itemId);
    if (it == items.end() || it->second < count) return false;

    it->second -= count;
    if (it->second ==  0) items.erase(it);
    return true;
}

int Inventory::count(const std::string& itemId) const {
    auto it = items.find(itemId);
    return it == items.end() ? 0 : it->second;
}

std::string Inventory::idAt(int index) const {
    if (index < 0 || index >= size()) return "";
    auto it = items.begin();
    std::advance(it, index);
    return it->first;
}
