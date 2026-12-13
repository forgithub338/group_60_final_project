#ifndef MONSTER_H
#define MONSTER_H
#include "Character.h"
#include "Inventory.h"
#include <string>
#include <vector>

enum class MonsterType { Slime, Wolf };

struct MonsterStats {
    const char* name;
    float size;
    int maxHp, atk, def;
    float speed;
    float aggroRange;
    float attackCooldown;
    int cultivationReward;
    ALLEGRO_COLOR color;
    std::vector<Drop> drops;
};

class Monster : public Character {
public:
    Monster(MonsterType type, float x, float y);

    void setTarget(Character* t) { target = t; }

    void update(double dt) override;
    void draw(float camX, float camY) const override;

    std::vector<ItemStack> rollDrops() const;
    int getCultivationReward() const { return stats->cultivationReward; }
    const char* getName() const { return stats->name; }

    static const MonsterStats& statsFor(MonsterType type);

    bool isType(MonsterType type) const { return stats == & statsFor(type); }

private:
    enum class State {Wander, Chase, Return };

    void wander(double dt);
    void chase(double dt);
    void returnHome(double dt);
    void moveToward(float tx, float ty, double dt);
    float distanceTo(float tx, float ty) const;

    const MonsterStats* stats;
    Character* target = nullptr;
    State state = State::Wander;

    float homeX, homeY;
    float wanderDX = 0, wanderDY = 0;
    float wanderTimer = 0;
    float respawnTimer = 0;
};

#endif