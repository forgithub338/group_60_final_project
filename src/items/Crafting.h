#ifndef CRAFTING_H
#define CRAFTING_H
#include <Inventory.h>
#include <allegro5/allegro_font.h>
#include <string>
#include <vector>

enum class Station { Forge, Furnace };

struct Recipe {
    std::string resultId;
    int resultCount;
    std::vector<ItemStack> inputs;
    Station station;
};

class Crafting {
public:
    static const std::vector<Recipe>& recipes();

    static bool canCraft(const Inventory& inv, const Recipe& r);
    static bool craft(Inventory& inv, const Recipe& r);

    static void drawPanel(const ALLEGRO_FONT* font, const Inventory& inv, int selected, float x, float y);
};

#endif