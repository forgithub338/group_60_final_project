#ifndef GATHERABLE_H
#define GATHERABLE_H
#include "Entity.h"
#include "Inventory.h"
#include <vector>

enum class GatherableType { SpiritHerb, IronOre, Tree, FireFlower };

struct GatherableStats {
    const char* name;
    float size;
    float gatherTime;
    float respawnTime;
    ALLEGRO_COLOR color;
    std::vector<Drop> drops;

    const char* requiredTool;
    const char* fastTool;
};

class Gatherable : public Entity {
public:
    Gatherable(GatherableType type, float x, float y);

    void update(double dt) override;
    void draw(float camX, float camY) const override;

    bool inReach(const Rect& who) const;
    bool gather(double dt);
    void cancelGather() { progress = 0; }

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