#ifndef CRAFTING_H
#define CRAFTING_H
#include <Inventory.h>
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

};

#endif