#include "Bear.h"
#include "Random.h"
#include "AudioManager.h"
#include <allegro5/allegro_primitives.h>
#include <algorithm>
#include <cmath>
#include <string>

namespace {
    constexpr float BODY_W = 100, BODY_H = 64;  // 碰撞框（只有身體下半部，熊的圖比這個大）；圖放大兩倍後 60×40 -> 100×64
    constexpr int   MAX_HP = 300, ATK = 20, DEF = 8;
    constexpr float WALK_SPEED   = 70;          // 追人的速度（主角 160，所以跑得掉）
    constexpr float CHARGE_SPEED = 380;         // 衝撞速度
    constexpr float AGGRO_RANGE  = 260;         // 主角離多近會被吵醒
    constexpr float LEASH_RANGE  = 500;         // 離家多遠就放棄、走回家
    constexpr float SWIPE_RANGE  = 110;         // 中心距離小於這個就拍（熊變大，70 -> 110）
    constexpr float CHARGE_MIN = 160, CHARGE_MAX = 360; // 這個距離之間才會衝撞（熊變大，120~320 -> 160~360）

    constexpr float WINDUP_TIME = 0.5f;         // 人立起來的預告時間（主角閃開的機會）
    constexpr float SWIPE_TIME  = 0.3f;
    constexpr float SWIPE_COOLDOWN = 1.0f;      // 拍完之後多久才能再拍
    constexpr float PREP_TIME   = 0.7f;         // 衝撞前蓄力（地上有紅色預警）
    constexpr float CHARGE_TIME = 0.9f;
    constexpr float TIRED_TIME  = 1.5f;         // 衝完喘氣，這時候不會反擊
    constexpr float CHARGE_COOLDOWN = 5.0f;
    constexpr float CHARGE_DAMAGE_SCALE = 1.6f; // 衝撞傷害 = ATK x 1.6

    constexpr float RESPAWN_TIME = 60.0f;
    constexpr int   CULTIVATION_REWARD = 150;

    const std::vector<Drop> DROPS = { 
        {"bear_paw", 1, 1, 1.0f}, 
        {"spirit_stone", 1, 2, 0.5f},
    };

    constexpr float FRAME_SIZE = 100 * SPRITE_SCALE;   // 圖檔 100×100，畫的時候放大
}

Bear::Bear(float x, float y) : Character(x, y, BODY_W, BODY_H, MAX_HP, ATK, DEF), homeX(x), homeY(y) {
    speed = WALK_SPEED;
    attackCooldown = SWIPE_COOLDOWN;
    color = al_map_rgb(110, 90, 70);
    lastX = x;
    lastY = y;
}

void Bear::changeState(State s, float duration) {
    state = s;
    stateTimer = duration;
    hitThisAttack = false;
}

void Bear::update(double dt) {
    tickTimers(dt);
    animTimer += dt;

    if (!alive) {
        respawnTimer -= dt;
        if (respawnTimer <= 0) {
            x = lastX = homeX;
            y = lastY = homeY;
            changeState(State::Sleep);
            revive();
        }
        return;
    }
    respawnTimer = RESPAWN_TIME;

    float moved = std::hypot(x - lastX, y - lastY);
    lastX = x;
    lastY = y;

    if (stateTimer > 0) stateTimer -= dt;
    if (chargeCooldown > 0) chargeCooldown -= dt;

    bool targetOk = target && target->isAlive();
    float distTarget = targetOk ? distanceTo(target->centerX(), target->centerY()) : 1e9f;
    float distHome = distanceTo(homeX + w/2, homeY + h/2);

    switch (state) {
    case State::Sleep:
        if(distTarget < AGGRO_RANGE){
            AudioManager::play("wolf_growl", 1.0f, 0.6f);
            changeState(State::Chase);
        }
        break;
    case State::Chase: {
        if (!targetOk || distHome > LEASH_RANGE) {
            changeState(State::Return);
            break;
        }
        
        float dx = target->centerX() - centerX();
        float dy = target->centerY() - centerY();
        float len = std::max(1.0f, std::hypot(dx, dy));

        if (chargeCooldown <= 0 && distTarget > CHARGE_MIN && distTarget < CHARGE_MAX) {
            dirX = dx / len; dirY = dy / len;
            facingRight = dirX >= 0;
            AudioManager::play("wolf_growl", 1.0f, 0.5f);
            changeState(State::ChargePrep, PREP_TIME);
            break;
        } else if (distTarget < SWIPE_RANGE && attackReady()) {
            dirX = dx / len; dirY = dy / len;
            facingRight = dirX >= 0;
            changeState(State::Windup, WINDUP_TIME);
            break;
        } else if (distTarget >= SWIPE_RANGE) {
            moveToward(target->centerX(), target->centerY(), WALK_SPEED, dt);
        }
        break;
    }
    case State::Windup:
        if (stateTimer <= 0) {
            AudioManager::play("attack_swing", 1.0f, 0.6f);
            changeState(State::Swipe, SWIPE_TIME);
        }
        break;
    case State::Swipe:
        if (!hitThisAttack && targetOk && swipeBox().intersects(target->hitbox())) {
            target->takeDamage(atk);
            AudioManager::play("player_hurt");
            hitThisAttack = true;
        }

        if (stateTimer <= 0) {
            startAttackCooldown();
            changeState(State::Chase);
        }
        break;
    case State::ChargePrep:
        if (stateTimer <= 0) {
            AudioManager::play("attack_swing", 1.0f, 0.4f);
            changeState(State::Charge, CHARGE_TIME);
        }
        break;
    case State::Charge:
        if (stateTimer < CHARGE_TIME - 0.5f && moved < 1.0f) {
            AudioManager::play("hit", 1.0f, 0.5f);
            changeState(State::Tired, TIRED_TIME);  
            break;
        }
        x += dirX * CHARGE_SPEED * dt;
        y += dirY * CHARGE_SPEED * dt;
        if (!hitThisAttack && targetOk && hitbox().intersects(target->hitbox())) {
            target->takeDamage((int)(atk * CHARGE_DAMAGE_SCALE));
            AudioManager::play("player_hurt");
            hitThisAttack = true;
        }
        if (stateTimer <= 0) changeState(State::Tired, TIRED_TIME);
        break;
    case State::Tired:
        if (stateTimer <= 0) {
            chargeCooldown = CHARGE_COOLDOWN;
            changeState(State::Chase);
        }
        break;
    case State::Return:
        moveToward(homeX + w/2, homeY + h/2, WALK_SPEED * 1.5f, dt);
        heal(2);
        if (distHome < 5) {
            hp = maxHp;
            changeState(State::Sleep);
        }
        break;
    }
}

void Bear::moveToward(float tx, float ty, float spd, double dt) {
    float dx = tx - centerX();
    float dy = ty - centerY();
    float len = std::max(1.0f, std::hypot(dx, dy));
    if (len < 1) return;

    float step = spd * dt;
    if (step > len) step = len;

    x += dx / len * step;
    y += dy / len * step;

    moveDX = dx / len;
    moveDY = dy / len;
    if (std::fabs(moveDX) > 0.1f) facingRight = moveDX > 0;
}

float Bear::distanceTo(float tx, float ty) const {
    return std::hypot(tx - centerX(), ty - centerY());
}

Rect Bear::swipeBox() const {
    float cx = centerX() + dirX * 64;
    float cy = centerY() + dirY * 64;
    return { cx - SWIPE_RANGE / 2, cy - SWIPE_RANGE / 2, SWIPE_RANGE, SWIPE_RANGE };
}

bool Bear::inCombat() const {
    return alive && state != State::Sleep && state != State::Return;
}

std::vector<ItemStack> Bear::rollDrops() const {
    std::vector<ItemStack> result;
    for (const Drop& d : DROPS) {
        if (chance(d.chance)) {
            result.push_back({ d.itemId, randInt(d.minCount, d.maxCount) });
        }
    }
    return result;
}

int Bear::getCultivationReward() const { return CULTIVATION_REWARD; }

// 依照狀態挑一張圖。flip = 要不要左右翻轉
ALLEGRO_BITMAP* Bear::currentFrame(bool& flip) const {
    int frame = 0;
    switch (state) {
        case State::Windup:     frame = 3; break;          // 人立
        case State::Swipe:      frame = 4; break;          // 拍下
        case State::Charge:     frame = 2; break;          // 衝撞
        case State::ChargePrep: frame = 0; break;
        case State::Tired:      frame = 5; break;          // 正面，喘氣
        case State::Sleep:      frame = 0; break;
        case State::Chase:
        case State::Return:
            if (std::fabs(moveDY) > std::fabs(moveDX) * 1.5f) frame = moveDY > 0 ? 5 : 6;  // 幾乎直上直下
            else frame = (int)(animTimer / 0.25f) % 2;     // 朝右兩張輪流 = 走路
            break;
    }
    bool imageFacingRight = (frame != 5 && frame != 6); 
    flip = imageFacingRight != facingRight;
    return frames ? frames[frame] : nullptr;
}

void Bear::draw(float camX, float camY) const {
    if (!alive) return;
    float sx = x - camX, sy = y - camY;
    float cx = sx + w / 2, cy = sy + h / 2;

    // ---- 預警：讓玩家看得出來要閃 ----
    if (state == State::ChargePrep) {
        // 衝撞路線：一條很粗的半透明紅線 = 旋轉過的長方形
        float len = CHARGE_SPEED * CHARGE_TIME;
        float a = 60 + 100 * (1 - stateTimer / PREP_TIME);   // 越接近衝出去越紅
        al_draw_line(cx, cy, cx + dirX * len, cy + dirY * len, al_map_rgba(160, 0, 0, (int)a), h);
    } else if (state == State::Windup) {
        Rect r = swipeBox();
        al_draw_filled_rectangle(r.x - camX, r.y - camY, r.x + r.w - camX, r.y + r.h - camY,
                                 al_map_rgba(160, 0, 0, 90));
    }

    // ---- 本體 ----
    bool flip = false;
    ALLEGRO_BITMAP* img = currentFrame(flip);
    float shake = (state == State::ChargePrep) ? std::sin(animTimer * 60) * 2 : 0;  // 蓄力時抖動
    if (img) {
        // 圖的底部中央對齊碰撞框的底部中央
        float dx = cx - FRAME_SIZE / 2 + shake;
        float dy = sy + h - FRAME_SIZE;
        // 被打到時染紅（al_draw_tinted_bitmap 會把每個像素乘上這個顏色）
        ALLEGRO_COLOR tint = hurtTimer > 0 ? al_map_rgb(255, 110, 110) : al_map_rgb(255, 255, 255);
        al_draw_tinted_scaled_bitmap(img, tint, 0, 0, al_get_bitmap_width(img), al_get_bitmap_height(img),
                                     dx, dy, FRAME_SIZE, FRAME_SIZE, flip ? ALLEGRO_FLIP_HORIZONTAL : 0);
    } else {
        Character::draw(camX, camY);
    }

    // 喘氣中：頭上轉圈的小星星
    if (state == State::Tired) {
        for (int i = 0; i < 3; i++) {
            float ang = animTimer * 4 + i * 2.094f;   // 2.094 = 120 度
            al_draw_filled_circle(cx + std::cos(ang) * 36, sy - 100 + std::sin(ang) * 12, 5,
                                  al_map_rgb(255, 230, 80));
        }
    }
}

void Bear::drawBossBar(const ALLEGRO_FONT* font, int screenW) const {
    if (!inCombat()) return;
    const float barW = 480, barH = 14;
    float bx = (screenW - barW) / 2, by = 80;
    float ratio = static_cast<float>(hp) / maxHp;

    std::string title = std::string(getName()) + "  " + std::to_string(hp) + " / " + std::to_string(maxHp);
    al_draw_text(font, al_map_rgb(0, 0, 0), screenW / 2 + 2, by - al_get_font_line_height(font) - 2,
                 ALLEGRO_ALIGN_CENTRE, title.c_str());
    al_draw_text(font, al_map_rgb(255, 200, 120), screenW / 2, by - al_get_font_line_height(font) - 4,
                 ALLEGRO_ALIGN_CENTRE, title.c_str());
    al_draw_filled_rectangle(bx - 2, by - 2, bx + barW + 2, by + barH + 2, al_map_rgb(20, 20, 20));
    al_draw_filled_rectangle(bx, by, bx + barW * ratio, by + barH, al_map_rgb(200, 50, 30));
    al_draw_rectangle(bx - 2, by - 2, bx + barW + 2, by + barH + 2, al_map_rgb(255, 200, 120), 2);
}