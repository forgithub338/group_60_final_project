#include "Inventory.h"
#include "ItemDB.h"
#include <allegro5/allegro_primitives.h>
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

void Inventory::draw(const ALLEGRO_FONT* font, float x, float y, int selected) const {
    const float W = 220;
    const float LINE = 16;

    int rows = items.empty() ? 1 : static_cast<int>(items.size());
    float h = 30 + rows * LINE + 20;

    al_draw_filled_rectangle(x, y, x+W, y+h, al_map_rgba(0, 0, 0, 200));
    al_draw_rectangle(x, y, x+W, y+h, al_map_rgb(200, 200, 200), 1);

    ALLEGRO_COLOR white = al_map_rgb(255, 255, 255);
    al_draw_text(font, al_map_rgb(255, 215, 0), x+10, y+8, 0, "Bag [I] close");

    if (items.empty()) {
        al_draw_text(font, al_map_rgb(150, 150, 150), x + 10, y + 26, 0, "(empty)");
        return;
    }

    float ty = y+26;
    int i = 0;
    for (const auto& [id, n] : items) {
        if (i == selected) al_draw_text(font, al_map_rgb(255, 215, 0), x + 10, ty, 0, ">");
        al_draw_text(font, white, x+10, ty, 0, id.c_str());
        al_draw_textf(font, white, x + W - 10, ty, ALLEGRO_ALIGN_RIGHT, "x%d", n);
        ty += LINE;
        i++;
    }
    al_draw_text(font, al_map_rgb(180, 180, 180), x + 10, ty + 4, 0, "ENTER: equip / set pill");
}