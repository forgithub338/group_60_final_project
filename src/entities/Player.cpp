#include "Player.h"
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
        { "練氣一層", "Qi 1", 100, 0.9f, 30, 4, 1 },
        { "練氣二層", "Qi 2", 200, 0.7f, 40, 5, 2 },
        { "練氣三層", "Qi 3", 400, 0.5f, 80, 8, 3 },
        { "築基期", "Foundation", 400, 0.0f, 100, 10, 4 },
    };

    const RealmInfo& info(Realm r) { return REALMS[static_cast<int>(r)]; }

    constexpr float PLAYER_SIZE = 32;
    constexpr float ATTACK_RANGE = 36;
    constexpr float FAIL_LOSS = 0.3f;
    constexpr float DEATH_LOSS = 0.2f;
    constexpr float BASE_COOLDOWN = 0.4f;
    constexpr float FOUNDATION_PILL_RATE = 0.8f;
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
}

void Player::update(double dt) {
    tickTimers(dt);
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
    swingTimer = 0.1f;
    return true;
}

Rect Player::attackBox() const {
    float cx = centerX() + faceX * ATTACK_RANGE;
    float cy = centerY() + faceY * ATTACK_RANGE;
    return { cx - ATTACK_RANGE / 2, cy - ATTACK_RANGE / 2, ATTACK_RANGE, ATTACK_RANGE };
}

void Player::draw(float camX, float camY) const {
    Character::draw(camX, camY);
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





