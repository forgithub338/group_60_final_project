#include "Crafting.h"
#include "ItemDB.h"
#include <allegro5/allegro_primitives.h>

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

void Crafting::drawPanel(const ALLEGRO_FONT* font, const Inventory& inv, int selected, float x, float y) {
    const float W = 530;
    const float LINE = 16;
    const std::vector<Recipe>& list = recipes();
    float h = 30 + list.size() * LINE + 20;

    al_draw_filled_rectangle(x, y, x + W, y + h, al_map_rgba(0, 0, 0, 200));
    al_draw_rectangle(x, y, x + W, y + h, al_map_rgb(200, 200, 200), 1);
    al_draw_text(font, al_map_rgb(255, 215, 0), x + 10, y + 8, 0, "Crafting  [R] close");

    float ty = y + 26;
    for (int i=0;i<static_cast<int>(list.size());++i) {
        const Recipe& r = list[i];
        ALLEGRO_COLOR c = canCraft(inv, r) ? al_map_rgb(255, 255, 255) : al_map_rgb(120, 120, 120);

        std::string need;
        for (const ItemStack& s : r.inputs) {
            if (!need.empty()) need += ", ";
            need += ItemDB::label(s.itemId) + " " + std::to_string(inv.count(s.itemId)) + "/" + std::to_string(s.count);
        }

        if (i == selected) al_draw_text(font, al_map_rgb(255, 215, 0), x+10, ty, 0, ">");
        al_draw_text(font, c, x+22, ty, 0, ItemDB::label(r.resultId).c_str());
        al_draw_text(font, c, x+160, ty, 0, need.c_str());
        ty += LINE;
    }
    al_draw_text(font, al_map_rgb(180, 180, 180), x+10, ty+4, 0, "UP/DOWN: select ENTER: craft");
}