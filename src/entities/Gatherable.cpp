#include "Gatherable.h"
#include "Random.h"
#include <allegro5/allegro_primitives.h>

namespace {
    constexpr float REACH = 12;
}

const GatherableStats& Gatherable::statsFor(GatherableType type) {
//                                        名字          大小  採集秒數  重生秒數  顏色
    static const GatherableStats HERB = { "Spirit Herb", 20, 1.5f, 10.0f, al_map_rgb(60, 220, 90),
        // 掉落：{物品id, 最少, 最多, 機率}  所需工具 加速工具
        {{"spirit_herb", 1, 2, 1.0f}}, nullptr, nullptr };
    static const GatherableStats ORE  = { "Iron Ore", 30, 3.0f, 15.0f, al_map_rgb(140, 140, 150),
        {{"iron_ore", 1, 2, 1.0f}, {"spirit_stone", 1, 1, 0.2f}}, "pickaxe", nullptr };
    static const GatherableStats TREE = { "Tree", 32, 3.0f, 15.0f, al_map_rgb(40, 120, 50),
        {{"wood", 1, 2, 1.0f}}, nullptr, "axe" };
    static const GatherableStats FIRE_FLOWER = { "Fire Flower", 24, 2.5f, 30.0f, al_map_rgb(220, 80, 60),
        {{"fire_flower", 1, 1, 1.0f}}, nullptr, nullptr };

    switch (type) {
        case GatherableType::IronOre: return ORE;
        case GatherableType::SpiritHerb: return HERB;
        case GatherableType::Tree: return TREE;
        case GatherableType::FireFlower: return FIRE_FLOWER;
        default: return TREE;
    }
}

Gatherable::Gatherable(GatherableType type, float x, float y) : Entity(x, y, statsFor(type).size, statsFor(type).size), stats(&statsFor(type)) {
    color = stats->color;
}

void Gatherable::update(double dt) {
    if (alive) return;

    respawnTimer -= dt;
    if (respawnTimer <= 0) {
        alive = true;
        progress = 0;
    }
}

bool Gatherable::inReach(const Rect& who) const {
    Rect area = { x - REACH, y - REACH, w + 2*REACH, h + 2*REACH };
    return alive && area.intersects(who);
}

bool Gatherable::gather(double dt) {
    if (!alive) return false;

    progress += dt;
    if (progress < stats->gatherTime) return false;   // 還沒採完

    kill();
    progress = 0;
    respawnTimer = stats->respawnTime;
    return true;
}

std::vector<ItemStack> Gatherable::rollDrops() const {
    std::vector<ItemStack> result;
    for (const Drop& d : stats->drops) {
        if (chance(d.chance)) {
            result.push_back({ d.itemId, randInt(d.minCount, d.maxCount) });
        }
    }
    return result;
}

void Gatherable::draw(float camX, float camY) const {
    if (!alive) return;
    Entity::draw(camX, camY);

    if (progress > 0) {
        float sx = x - camX;
        float sy = y - camY;
        float ratio = progress / stats->gatherTime;
        al_draw_filled_rectangle(sx, sy - 8, sx + w, sy - 3, al_map_rgb(50, 50, 50));
        al_draw_filled_rectangle(sx, sy - 8, sx + w * ratio, sy - 3, al_map_rgb(255, 220, 80));
    }
}

float Gatherable::toolSpeed(const Inventory& inv) const {
    if (stats->requiredTool && !inv.has(stats->requiredTool, 1)) return 0;
    if (stats->fastTool && inv.has(stats->fastTool, 1)) return 2;
    return 1;
}