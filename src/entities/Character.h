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

    // 作弊模式用：無敵（takeDamage 直接不扣血）、改移動速度
    void setInvincible(bool on) { invincible = on; }
    bool isInvincible() const { return invincible; }
    void setSpeed(float s) { speed = s; }
    float getSpeed() const { return speed; }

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
    bool invincible = false;   // 作弊模式：true 時不會受傷
};

#endif
