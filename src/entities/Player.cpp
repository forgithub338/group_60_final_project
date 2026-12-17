#include "Player.h"
#include "Text.h"
#include "Random.h"
#include "ItemDB.h"
#include <allegro5/allegro_primitives.h>
#include <cmath>

namespace {
    struct RealmInfo {
        const char* name;
        const char* label;
        int need;
        float successRate;
        int hpBonus, atkBonus, defBonus;
    };

    const RealmInfo REALMS[] = {
        { TXT_REALM_QI_1, TXT_REALM_QI_1_EN, 100, 0.9f, 30, 4, 1 },
        { TXT_REALM_QI_2, TXT_REALM_QI_2_EN, 200, 0.7f, 40, 5, 2 },
        { TXT_REALM_QI_3, TXT_REALM_QI_3_EN, 400, 0.5f, 80, 8, 3 },
        { TXT_REALM_FOUNDATION, TXT_REALM_FOUNDATION_EN, 400, 0.0f, 100, 10, 4 },
    };

    const RealmInfo& info(Realm r) { return REALMS[static_cast<int>(r)]; }

    constexpr float PLAYER_SIZE = 32;     // 碰撞框 32×32 = 腳底那一塊（圖放大兩倍，但碰撞框不變，才走得過一格寬的路）
    constexpr float ATTACK_RANGE = 56;    // 圖放大後劍也變長，攻擊範圍 36 -> 56
    constexpr float FAIL_LOSS = 0.3f;
    constexpr float DEATH_LOSS = 0.2f;
    constexpr float BASE_COOLDOWN = 0.4f;
    constexpr float FOUNDATION_PILL_RATE = 0.8f;

    constexpr float SWING_TIME = 0.2f;
    constexpr float WALK_FRAME = 0.15f;
}

Player::Player(float x, float y) : Character(x, y, PLAYER_SIZE, PLAYER_SIZE, 100, 10, 2) {
    speed = 160.0f;
    attackCooldown = BASE_COOLDOWN;
    color = al_map_rgb(80, 200, 120);
}

void Player::setMoveDir(int dx, int dy) {
    moveX = dx;
    moveY = dy;
    if (dx != 0 || dy != 0) { faceX = dx, faceY = dy; }
    if (dx != 0) facingLeft = dx < 0;
}

void Player::update(double dt) {
    tickTimers(dt);
    animTimer += dt;
    if (swingTimer > 0) swingTimer -= dt;
    if (!alive) return;

    float dx = moveX, dy = moveY;
    if (dx != 0 && dy !=0) {
        dx /= std::sqrt(2.0f);
        dy /= std::sqrt(2.0f);
    }

    x += dx * speed * dt;
    y += dy * speed * dt;
}

bool Player::tryAttack() {
    if (!alive || !attackReady()) return false;
    startAttackCooldown();
    swingTimer = SWING_TIME;
    return true;
}

Rect Player::attackBox() const {
    float cx = centerX() + faceX * ATTACK_RANGE;
    float cy = centerY() + faceY * ATTACK_RANGE;
    return { cx - ATTACK_RANGE / 2, cy - ATTACK_RANGE / 2, ATTACK_RANGE, ATTACK_RANGE };
}

ALLEGRO_BITMAP* Player::currentFrame(bool& flip) const {
    flip = false;
    if (!frames) return nullptr;

    // 1. 正在揮劍：前半段 attack_0、後半段 attack_1（攻擊圖只有朝右，朝左就翻）
    if (swingTimer > 0) {
        flip = facingLeft;
        return swingTimer > SWING_TIME / 2 ? frames[6] : frames[7];
    }

    // 2. 決定方向：只按上下 -> 用 down / up 的圖；其他（左右、斜走）-> 用側面的圖
    int base;
    if (faceX == 0 && faceY > 0) base = 0;        // down
    else if (faceX == 0 && faceY < 0) base = 2;   // up
    else { base = 4; flip = facingLeft; }         // right（往左就翻轉）

    // 3. 有在走 -> 兩張輪流；站著 -> 固定第一張
    bool moving = (moveX != 0 || moveY != 0);
    int step = moving ? (int)(animTimer / WALK_FRAME) % 2 : 0;
    return frames[base + step];
}

void Player::draw(float camX, float camY) const {
    bool flip = false;
    ALLEGRO_BITMAP* img = currentFrame(flip);
    if (img) {
        // 被打到時染紅（al_draw_tinted_bitmap 會把每個像素的顏色乘上 tint）
        ALLEGRO_COLOR tint = hurtTimer > 0 ? al_map_rgb(255, 110, 110) : al_map_rgb(255, 255, 255);
        // 放大 SPRITE_SCALE 倍來畫；圖的「底部中央」對齊碰撞框的底部中央（腳踩在碰撞框上）
        float bw = al_get_bitmap_width(img), bh = al_get_bitmap_height(img);
        float dw = bw * SPRITE_SCALE, dh = bh * SPRITE_SCALE;
        float dx = x - camX + w / 2 - dw / 2;
        float dy = y - camY + h - dh;
        al_draw_tinted_scaled_bitmap(img, tint, 0, 0, bw, bh, dx, dy, dw, dh,
                                     flip ? ALLEGRO_FLIP_HORIZONTAL : 0);
    } else {
        Character::draw(camX, camY);   // 圖沒載到 -> 維持原本的色塊
    }

    if (swingTimer > 0) {
        Rect a = attackBox();
        al_draw_rectangle(a.x - camX, a.y - camY, a.x + a.w - camX, a.y + a.h - camY, al_map_rgb(255, 255, 180), 2);
    }
}

void Player::addCultivation(int amount) {
    cultivation += amount;
}

int Player::cultivationNeeded() const {
    return info(realm).need;
}

bool Player::canBreakthrough() const {
    return realm != Realm::Foundation && cultivation >= cultivationNeeded();
}

BreakthroughResult Player::tryBreakthrough() {
    if (realm == Realm::Foundation) return BreakthroughResult::MaxRealm;
    if (cultivation < cultivationNeeded()) return BreakthroughResult::NotEnough;

    const RealmInfo& cur = info(realm);
    float rate = cur.successRate;
    if (realm == Realm::Qi3 && foundationPillEaten) {
        rate = FOUNDATION_PILL_RATE;
        foundationPillEaten = false;
    }
    if(chance(rate)) {
        cultivation -= cur.need;
        maxHp += cur.hpBonus;
        atk += cur.atkBonus;
        def += cur.defBonus;
        hp = maxHp;
        realm = static_cast<Realm>(static_cast<int>(realm) + 1);
        return BreakthroughResult::Success;
    }

    cultivation -= static_cast<int>(cur.need * FAIL_LOSS);
    return BreakthroughResult::Failed;
}

void Player::onDeath(float respawnX, float respawnY) {
    cultivation -= static_cast<int>(cultivation * DEATH_LOSS);
    x = respawnX; y = respawnY;
    revive();
}

const char* Player::realmName() const { return info(realm).name; }
const char* Player::realmLabel() const { return info(realm).label; }

bool Player::equipWeapon(const std::string& itemId) {
    const ItemInfo* item = ItemDB::find(itemId);
    if (!item || item->type != ItemType::Weapon) return false;
    if (!inventory.remove(itemId, 1)) return false;

    if (!weaponId.empty()) inventory.add({ weaponId, 1 });
    weaponId = itemId;
    attackCooldown = BASE_COOLDOWN * item->cooldownScale;
    return true;
}

int Player::attackPower() const {
    const ItemInfo* weapon = ItemDB::find(weaponId);
    return atk + (weapon ? weapon->atkBonus : 0);
}

bool Player::setPill(const std::string& itemId) {
    const ItemInfo* item = ItemDB::find(itemId);
    if (!item || item->type != ItemType::Pill) return false;
    int n = inventory.count(itemId);
    if (n == 0) return false;
    inventory.remove(itemId, n);
    
    if (pillSlot.itemId == itemId) {
        pillSlot.count += n;
        return true;
    }
    if (pillSlot.count > 0) inventory.add(pillSlot);
    pillSlot = { itemId, n };
    return true;
}

bool Player::unequipPill() {
    if (pillSlot.count <= 0) return false;
    inventory.add(pillSlot);
    pillSlot = { "", 0 };
    return true;
}

PillResult Player::eatPill() {
    if (pillSlot.count <= 0) return PillResult::Empty;

    if (pillSlot.itemId == "foundation_pill") {
        if (realm != Realm::Qi3) return PillResult::WrongRealm;
        if (foundationPillEaten) return PillResult::AlreadyActive;
        foundationPillEaten = true;
    } else {
        const ItemInfo* item = ItemDB::find(pillSlot.itemId);
        heal(item->heal);
        addCultivation(item->cultivation);
    }

    pillSlot.count--;
    if (pillSlot.count == 0) pillSlot.itemId = "";
    return PillResult::Eaten;
}





