#ifndef CHARACTER_H
#define CHARACTER_H
#include "Entity.h"

class Character : public Entity {
public:
    Character(float x, float y, float w, float h, int maxHp, int atk, int def);

    int takeDamage(int attackerAtk);
    void heal(int amount);
    void revive();

    bool isDead() const { return hp <= 0; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getAtk() const { return atk; }
    int getDef() const { return def; }
    
    void clampTo(float worldW, float worldH);

    void draw(float camX, float camY) const override;

protected:
    void tickTimers(double dt);
    bool attackReady() const { return attackTimer <= 0; }
    void startAttackCooldown() { attackTimer = attackCooldown; }

    void drawHpBar(float sx, float sy) const;

    int maxHp, hp;
    int atk, def;
    float speed = 100.0f;

    float attackTimer = 0.0f;
    float attackCooldown = 1.0f;
    float hurtTimer = 0.0f;
};

#endif