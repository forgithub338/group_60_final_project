#include "Monster.h"
#include "Random.h"
#include "AudioManager.h"
#include <cmath>

namespace {
    constexpr float LEASH_RANGE = 300;
    constexpr float RESPAWN_TIME = 8.0f;
    constexpr float ATTACK_REACH = 8;     // 怪物變大後，咬人的距離也放寬一點（4 -> 8）

    constexpr float ATTACK_ANIM_TIME = 0.3f;
}

const MonsterStats& Monster::statsFor(MonsterType type) {
    // size = 碰撞框邊長。圖放大兩倍後，碰撞框也跟著調大到差不多包住身體（靈液怪 28 -> 44、妖狼 36 -> 52）
    static const MonsterStats SLIME = { "Slime", 44,  40,  6,  0,  60, 150, 1.0f, 15,
        al_map_rgb(90, 160, 230), {{"slime_gel", 1, 2, 1.0f}, {"spirit_herb", 1, 1, 0.3f}}};
    static const MonsterStats WOLF  = { "Wolf",  52,  90, 14,  3, 110, 220, 0.8f, 40,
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
    animTimer += dt;
    if (attackAnimTimer > 0) attackAnimTimer -= dt;
    moveDX = moveDY = 0;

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

    float oldX = x, oldY = y;

    switch (state) {
        case State::Wander: wander(dt); break;
        case State::Chase: chase(dt); break;
        case State::Return: returnHome(dt); break;
    }

    moveDX = x - oldX;
    moveDY = y - oldY;
    if (std::fabs(moveDX) > 0.01f) facingRight = moveDX > 0;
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
            attackAnimTimer = ATTACK_ANIM_TIME;
            if (std::fabs(target->centerX() - centerX() > 1)) facingRight = target->centerX() > centerX();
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

// animations
// 靈液怪：移動時一直「壓扁 -> 彈起來 -> 落地」循環；站著時偶爾壓扁一下像在呼吸
ALLEGRO_BITMAP* Monster::slimeFrame() const {
    if (attackAnimTimer > 0) return frames[2];                 // 撲上去 = jump

    bool moving = std::fabs(moveDX) + std::fabs(moveDY) > 0.01f;
    if (moving) {
        float t = std::fmod(animTimer, 0.6f);                  // 0.6 秒跳一次
        if (t < 0.15f) return frames[1];                       // squash：蓄力
        if (t < 0.40f) return frames[2];                       // jump：在空中
        return frames[0];                                      // idle：落地
    }
    return std::fmod(animTimer, 1.2f) < 0.15f ? frames[1] : frames[0];
}

// 妖狼：追人時用跑步圖，閒晃時慢慢走，幾乎直上直下時用上 / 下的圖
ALLEGRO_BITMAP* Monster::wolfFrame() const {
    if (attackAnimTimer > 0)                                   // 咬：前半 attack_0、後半 attack_1
        return attackAnimTimer > ATTACK_ANIM_TIME / 2 ? frames[3] : frames[4];

    bool moving = std::fabs(moveDX) + std::fabs(moveDY) > 0.01f;
    if (!moving) return frames[0];

    if (std::fabs(moveDY) > std::fabs(moveDX) * 1.5f)          // 幾乎垂直移動
        return moveDY > 0 ? frames[5] : frames[6];

    if (state == State::Chase)                                 // 追人：run 和 right_1 快速輪流
        return (int)(animTimer / 0.12f) % 2 ? frames[2] : frames[1];
    return frames[(int)(animTimer / 0.25f) % 2];               // 閒晃：right_0 / right_1
}

// 依照怪物種類挑圖。兩種怪的圖都是朝右畫的，所以朝左就翻轉
ALLEGRO_BITMAP* Monster::currentFrame(bool& flip) const {
    flip = !facingRight;
    if (!frames) return nullptr;
    return isType(MonsterType::Wolf) ? wolfFrame() : slimeFrame();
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
    float sx = x - camX; float sy = y - camY;

    bool flip = false;
    ALLEGRO_BITMAP* img = currentFrame(flip);   
    if (img) {
        // 圖的「底部中央」對齊碰撞框的底部中央（圖的大小直接問 bitmap，靈液怪 40、妖狼 48 都通用）
        // 畫的時候放大 SPRITE_SCALE 倍
        float bw = al_get_bitmap_width(img), bh = al_get_bitmap_height(img);
        float iw = bw * SPRITE_SCALE, ih = bh * SPRITE_SCALE;
        float dx = sx + w / 2 - iw / 2;
        float dy = sy + h - ih;
        ALLEGRO_COLOR tint = hurtTimer > 0 ? al_map_rgb(255, 110, 110) : al_map_rgb(255, 255, 255);
        al_draw_tinted_scaled_bitmap(img, tint, 0, 0, bw, bh, dx, dy, iw, ih,
                                     flip ? ALLEGRO_FLIP_HORIZONTAL : 0);
    } else {
        Character::draw(camX, camY);   // 圖沒載到 -> 維持原本的色塊
    }

    if (hp < maxHp) drawHpBar(x - camX, y - camY);
}