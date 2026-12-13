#include "Monster.h"
#include "Random.h"
#include "AudioManager.h"
#include <cmath>

namespace {
    constexpr float LEASH_RANGE = 300;
    constexpr float RESPAWN_TIME = 8.0f;
    constexpr float ATTACK_REACH = 4;
}

const MonsterStats& Monster::statsFor(MonsterType type) {
    static const MonsterStats SLIME = { "Slime", 28,  40,  6,  0,  60, 150, 1.0f, 15,
        al_map_rgb(90, 160, 230), {{"slime_gel", 1, 2, 1.0f}, {"spirit_herb", 1, 1, 0.3f}}};
    static const MonsterStats WOLF  = { "Wolf",  36,  90, 14,  3, 110, 220, 0.8f, 40,
        al_map_rgb(150, 110, 80), {{"wolf_fang", 1, 1, 0.8f}, {"wolf_pelt", 1, 1, 0.5f}}};

    switch (type) {
        case MonsterType::Wolf: return WOLF;
        case MonsterType::Slime:
        default: return SLIME;
    }
}

Monster::Monster(MonsterType type, float x, float y) : Character(x, y, statsFor(type).size, statsFor(type).size, 
    statsFor(type).maxHp, statsFor(type).atk, statsFor(type).def), stats(&statsFor(type)), homeX(x), homeY(y) {

    speed = stats->speed;
    attackCooldown = stats->attackCooldown;
    color = stats->color;
}

void Monster::update(double dt) {
    tickTimers(dt);

    if (!alive) {
        respawnTimer -= dt;
        if (respawnTimer <= 0) {
            x = homeX;
            y = homeY;
            state = State::Wander;
            revive();
        }
        return;
    }

    respawnTimer = RESPAWN_TIME;

    bool targetOk = target && target->isAlive();
    float distTarget = targetOk ? distanceTo(target->centerX(), target->centerY()) : 1e9f;
    float distHome = distanceTo(homeX + w/2, homeY + h/2);

    switch (state) {
        case State::Wander:
            if (distTarget < stats->aggroRange) state = State::Chase;
            break;
        case State::Chase:
            if (!targetOk || distHome > LEASH_RANGE) state = State::Return;
            break;
        case State::Return:
            if (distHome < 5) state = State::Wander;
            break;
    }

    switch (state) {
        case State::Wander: wander(dt); break;
        case State::Chase: chase(dt); break;
        case State::Return: returnHome(dt); break;
    }
}

void Monster::wander(double dt) {
    wanderTimer -= dt;
    if (wanderTimer <= 0) {
        wanderTimer = randFloat(1.0f, 3.0f);
        if (randInt(0, 2) == 0) {
            wanderDX = wanderDY = 0;
        } else {
            float angle = randFloat(0, 2 * 3.1415926f);
            wanderDX = std::cos(angle);
            wanderDY = std::sin(angle);
        }
    }

    x += wanderDX * speed * 0.4f * dt;
    y += wanderDY * speed * 0.4f * dt;

    if (distanceTo(homeX + w/2, homeY + h/2) > 100) {
        wanderDX -= wanderDX;
        wanderDY -= wanderDY;
    }
}

void Monster::chase(double dt) {
    Rect reach = { x - ATTACK_REACH, y - ATTACK_REACH, w + 2*ATTACK_REACH, h + 2*ATTACK_REACH };
    if (reach.intersects(target->hitbox())) {
        if (attackReady()) {
            target->takeDamage(atk);
            AudioManager::play("player_hurt");
            startAttackCooldown();
        }
    } else {
        moveToward(target->centerX(), target->centerY(), dt);
    }
}

void Monster::returnHome(double dt) {
    moveToward(homeX + w/2, homeY+ h/2, dt);
    heal(1);
}

void Monster::moveToward(float tx, float ty, double dt) {
    float dx = tx - centerX();
    float dy = ty - centerY();
    float len = std::sqrt(dx*dx + dy*dy);
    if (len < 1) return;

    float step = speed * dt;
    if (step > len) step = len;

    x += dx / len * step;
    y += dy / len * step;
}

float Monster::distanceTo(float tx, float ty) const {
    float dx = tx - centerX();
    float dy = ty - centerY();
    return std::sqrt(dx*dx + dy*dy);
}

std::vector<ItemStack> Monster::rollDrops() const {
    std::vector<ItemStack> result;
    for (const Drop& d : stats->drops) {
        if (chance(d.chance)) {
            result.push_back({ d.itemId, randInt(d.minCount, d.maxCount) });
        }
    }
    return result;
}

void Monster::draw(float camX, float camY) const {
    if (!alive) return;
    Character::draw(camX, camY);
    if (hp < maxHp) drawHpBar(x - camX, y - camY);
}