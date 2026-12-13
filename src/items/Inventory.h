#ifndef INVENTORY_H
#define INVENTORY_H
#include <allegro5/allegro_font.h>
#include <map>
#include <string>
#include <vector>

struct ItemStack {
    std::string itemId;
    int count;
};

struct Drop {
    std::string itemId;
    int minCount, maxCount;
    float chance;
};

class Inventory {
public:
    void add(const std::string& itemId, int count);
    void add(const ItemStack& stack) { add(stack.itemId, stack.count); }

    bool remove(const std::string& itemId, int count);

    int count(const std::string& itemId) const;
    bool has(const std::string& itemId, int count) const { return this->count(itemId) >= count; }
    bool empty() const { return items.empty(); }

    int size() const { return static_cast<int>(items.size()); }
    std::string idAt(int index) const;

    void draw(const ALLEGRO_FONT* font, float x, float y, int selected = -1) const;

private:
    std::map<std::string, int> items;
};

#endif