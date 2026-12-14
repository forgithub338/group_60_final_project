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

    // 圖片：PlayScene 載入後把陣列交給怪物（怪物自己不負責 destroy）
    //   靈液怪 3 張：idle, squash, jump
    //   妖狼   7 張：right_0, right_1, run, attack_0, attack_1, down_0, up_0
    void setFrames(ALLEGRO_BITMAP* const* f) { frames = f; }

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

    ALLEGRO_BITMAP* currentFrame(bool& flip) const;
    ALLEGRO_BITMAP* slimeFrame() const;
    ALLEGRO_BITMAP* wolfFrame() const;

    const MonsterStats* stats;
    Character* target = nullptr;
    State state = State::Wander;

    float homeX, homeY;
    float wanderDX = 0, wanderDY = 0;
    float wanderTimer = 0;
    float respawnTimer = 0;

    // animations
    ALLEGRO_BITMAP* const* frames = nullptr;
    float animTimer = 0;
    float attackAnimTimer = 0;   // > 0 代表正在播咬人 / 撲人的動畫
    float moveDX = 0, moveDY = 0; // 這一幀移動了多少（用來判斷有沒有在走、往哪走）
    bool facingRight = true;
};

#endif