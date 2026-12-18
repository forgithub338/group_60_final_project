#include "Crafting.h"

const std::vector<Recipe>& Crafting::recipes() {
    static const std::vector<Recipe> RECIPES = {
        // 成品              數量  材料                                                    地點
        { "axe",             1, {{"wood", 3}},                                           Station::Forge },
        { "pickaxe",         1, {{"wood", 3}, {"wolf_fang", 1}},                         Station::Forge },
        { "iron_sword",      1, {{"iron_ore", 3}, {"wood", 2}},                          Station::Forge },
        { "fang_sword",      1, {{"wolf_fang", 4}, {"iron_ore", 2}, {"wolf_pelt", 1}},   Station::Forge },
        { "heal_pill",       1, {{"spirit_herb", 2}},                                    Station::Furnace },
        { "qi_pill",         1, {{"spirit_herb", 2}, {"slime_gel", 2}},                  Station::Furnace },
        { "foundation_pill", 1, {{"fire_flower", 1}, {"bear_paw", 1}, {"iron_ore", 2}},  Station::Furnace },
    };
    return RECIPES;
}

bool Crafting::canCraft(const Inventory& inv, const Recipe& r) {
    for (const ItemStack& need : r.inputs) {
        if (!inv.has(need.itemId, need.count)) return false;
    }
    return true;
}

bool Crafting::craft(Inventory& inv, const Recipe& r) {
    if (!canCraft(inv, r)) return false;
    for (const ItemStack& need : r.inputs) inv.remove(need.itemId, need.count);
    inv.add({ r.resultId, r.resultCount });
    return true;
}
