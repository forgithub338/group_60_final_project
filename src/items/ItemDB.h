#ifndef ITEMDB_H
#define ITEMDB_H
#include <string>

enum class ItemType {
    Material, Weapon, Tool, Pill
};

struct ItemInfo {
    const char* id;
    const char* name;
    const char* label;
    ItemType type;

    // for weapon
    int atkBonus;
    float cooldownScale;

    //for pill
    int heal;
    int cultivation;
};

class ItemDB {
public:
    static const ItemInfo* find(const std::string& id);

    static std::string name(const std::string& id);

    static std::string label(const std::string& id);
};

#endif