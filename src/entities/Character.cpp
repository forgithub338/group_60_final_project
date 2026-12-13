#include "Character.h"
#include <allegro5/allegro_primitives.h>
#include <algorithm>

Character::Character(float x, float y, float w, float h, int maxHp, int atk, int def) 
    : Entity(x, y, w, h), maxHp(maxHp), hp(maxHp), atk(atk), def(def) {}

int Character::takeDamage(int attackerAtk) {
    if (!alive) return 0;
    int dmg = std::max(1, attackerAtk - def);

    hp -= dmg;
    hurtTimer = 0.15f;
    if (hp <= 0) {
        hp = 0;
        kill();
    }
    return dmg;
}

void Character::heal(int amount) {
    hp = std::min(maxHp, hp + amount);
}

void Character::revive() {
    hp = maxHp;
    alive = true;
    hurtTimer = 0;
    attackTimer = 0;
}

void Character::clampTo(float worldW, float worldH) {
    x = std::clamp(x, 0.0f, worldW - w);
    y = std::clamp(y, 0.0f, worldH - h);
}

void Character::tickTimers(double dt) {
    if (attackTimer > 0) attackTimer -= dt;
    if (hurtTimer > 0) hurtTimer -= dt;
}

void Character::draw(float camX, float camY) const {
    Entity::draw(camX, camY);

    float sx = x - camX;
    float sy = y - camY;

    if (hurtTimer > 0) {
        al_draw_filled_rectangle(sx, sy, sx+w, sy+h, al_map_rgba(128, 0, 0, 128));
    }
}

void Character::drawHpBar(float sx, float sy) const {
    const float barH = 5;
    float ratio = static_cast<float>(hp) / maxHp;

    al_draw_filled_rectangle(sx, sy-barH-3,sx+w, sy-3, al_map_rgb(50, 50, 50));
    al_draw_filled_rectangle(sx, sy-barH-3, sx+w*ratio, sy-3, al_map_rgb(220, 40, 40));
}