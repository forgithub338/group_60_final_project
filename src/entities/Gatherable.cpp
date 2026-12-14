#include "Gatherable.h"
#include "Random.h"
#include <allegro5/allegro_primitives.h>

namespace {
    constexpr float REACH = 20;   // 離碰撞框多近可以採（物件變大後 12 -> 20）
}

const GatherableStats& Gatherable::statsFor(GatherableType type) {
    // 大小 = 圖畫出來的邊長，都是原本的兩倍（靈草 20->40、鐵礦 30->60、火靈花 24->48）。
    // 樹統一成 64（= 原本地圖上 T 大樹的大小，也是原本小樹 t 的兩倍）。
    // 碰撞框只包住底部，所以主角可以走到樹冠、草叢後面。
//                                        名字         大小  碰撞寬 碰撞高  採集秒數  重生秒數  顏色
    static const GatherableStats HERB = { "Spirit Herb", 40,  28, 14,    1.5f, 10.0f, al_map_rgb(60, 220, 90),
        // 掉落：{物品id, 最少, 最多, 機率}  所需工具 加速工具
        {{"spirit_herb", 1, 2, 1.0f}}, nullptr, nullptr };
    static const GatherableStats ORE  = { "Iron Ore",    60,  44, 24,    3.0f, 15.0f, al_map_rgb(140, 140, 150),
        {{"iron_ore", 1, 2, 1.0f}, {"spirit_stone", 1, 1, 0.2f}}, "pickaxe", nullptr };
    static const GatherableStats TREE = { "Tree",        64,  32, 20,    3.0f, 15.0f, al_map_rgb(40, 120, 50),
        {{"wood", 1, 2, 1.0f}}, nullptr, "axe" };
    static const GatherableStats FIRE_FLOWER = { "Fire Flower", 48, 24, 14, 2.5f, 30.0f, al_map_rgb(220, 80, 60),
        {{"fire_flower", 1, 1, 1.0f}}, nullptr, nullptr };

    switch (type) {
        case GatherableType::IronOre: return ORE;
        case GatherableType::SpiritHerb: return HERB;
        case GatherableType::Tree: return TREE;
        case GatherableType::FireFlower: return FIRE_FLOWER;
        default: return TREE;
    }
}

// Entity 的 (x, y, w, h) 存的是碰撞框：圖從 (x, y) 開始畫 size × size，碰撞框在圖的底部中央
Gatherable::Gatherable(GatherableType type, float x, float y)
    : Entity(x + (statsFor(type).size - statsFor(type).hitW) / 2,   // 置中
             y + statsFor(type).size - statsFor(type).hitH,          // 貼齊圖的底部
             statsFor(type).hitW, statsFor(type).hitH),
      stats(&statsFor(type)) {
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

    // 圖的範圍：底部中央對齊碰撞框的底部中央
    float size = stats->size;
    float sx = x + w / 2 - size / 2 - camX;
    float sy = visualTop() - camY;
    if (sprite) {
        al_draw_scaled_bitmap(sprite, 0, 0, al_get_bitmap_width(sprite), al_get_bitmap_height(sprite),
                              sx, sy, size, size, 0);
    } else {
        al_draw_filled_rectangle(sx, sy, sx + size, sy + size, color);
    }

    // 採集進度條：畫在圖的上面
    if (progress > 0) {
        float ratio = progress / stats->gatherTime;
        al_draw_filled_rectangle(sx, sy - 8, sx + size, sy - 3, al_map_rgb(50, 50, 50));
        al_draw_filled_rectangle(sx, sy - 8, sx + size * ratio, sy - 3, al_map_rgb(255, 220, 80));
    }
}

float Gatherable::toolSpeed(const Inventory& inv) const {
    if (stats->requiredTool && !inv.has(stats->requiredTool, 1)) return 0;
    if (stats->fastTool && inv.has(stats->fastTool, 1)) return 2;
    return 1;
}