#ifndef GATHERABLE_H
#define GATHERABLE_H
#include "Entity.h"
#include "Inventory.h"
#include <vector>

enum class GatherableType { SpiritHerb, IronOre, Tree, FireFlower };

struct GatherableStats {
    const char* name;
    float size;          // 圖畫出來的邊長（已經是放大兩倍後的大小）
    float hitW, hitH;    // 碰撞框大小：只包住底部（樹幹、礦石底座），放在圖的底部中央
    float gatherTime;
    float respawnTime;
    ALLEGRO_COLOR color;
    std::vector<Drop> drops;

    const char* requiredTool;
    const char* fastTool;
};

class Gatherable : public Entity {
public:
    // (x, y) = 地圖上那一格的左上角；圖從這裡往右下畫 size × size，碰撞框放在圖的底部中央
    Gatherable(GatherableType type, float x, float y);

    void update(double dt) override;
    void draw(float camX, float camY) const override;
    float visualTop() const override { return y + h - stats->size; }

    bool inReach(const Rect& who) const;
    bool gather(double dt);
    void cancelGather() { progress = 0; }
    bool isGathering() const { return progress > 0; }

    std::vector<ItemStack> rollDrops() const;
    const char* getName() const { return stats->name; }

    float toolSpeed(const Inventory& inv) const;
    const char* getRequiredTool() const { return stats->requiredTool; }

    static const GatherableStats& statsFor(GatherableType type);
private:
    const GatherableStats* stats;
    float progress = 0;
    float respawnTimer = 0;

};

#endif