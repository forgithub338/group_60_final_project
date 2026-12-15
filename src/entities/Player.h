#ifndef PLAYER_H
#define PLAYER_H
#include "Character.h"
#include "Inventory.h"
#include <string>

enum class Realm { Qi1, Qi2, Qi3, Foundation };
enum class BreakthroughResult { Success, Failed, NotEnough, MaxRealm };
enum class PillResult { Eaten, Empty, WrongRealm, AlreadyActive };

class Player : public Character {
public:
    Player(float x, float y);

    void setFrames(ALLEGRO_BITMAP* const* f) { frames = f; }

    void setMoveDir(int dx, int dy);
    void update(double dt) override;
    void draw(float camX, float camY) const override;
    // 主角圖 48×48，人物實際從第 15 列畫到底（上面是透明），放大後頭頂 = 腳底往上 33×SPRITE_SCALE
    float visualTop() const override { return y + h - 33 * SPRITE_SCALE; }

    // 戰鬥
    bool tryAttack();
    Rect attackBox() const;

    // 修為 & 境界
    void addCultivation(int amount);
    bool canBreakthrough() const;
    BreakthroughResult tryBreakthrough();
    void onDeath(float respawnX, float respawnY);

    int getCultivation() const { return cultivation; }
    int cultivationNeeded() const;
    Realm getRealm() const { return realm; }
    bool reachedFoundation() const { return realm == Realm::Foundation; }
    const char* realmName() const;
    const char* realmLabel() const;

    Inventory& getInventory() { return inventory; }
    const Inventory& getInventory() const { return inventory; }

    // 武器欄
    bool equipWeapon(const std::string& itemId);
    const std::string& getWeapon() const { return weaponId; }
    int attackPower() const;

    // 丹藥欄
    bool setPill(const std::string& itemId);
    bool unequipPill();   // 丹藥欄的丹藥全部放回背包，欄位清空
    const ItemStack& getPillSlot() const { return pillSlot; }
    PillResult eatPill();
    bool foundationPillActive() const { return foundationPillEaten; }

protected:
    ALLEGRO_BITMAP* currentFrame(bool& flip) const;

    int moveX = 0, moveY = 0;
    int faceX = 0, faceY = 0;
    float swingTimer = 0;

    Inventory inventory;

    int cultivation = 0;
    Realm realm = Realm::Qi1;

    std::string weaponId = "wooden_sword";
    ItemStack pillSlot = { "", 0 };
    bool foundationPillEaten = false;

    bool facingLeft = true;
    float animTimer = 0;

    ALLEGRO_BITMAP* const* frames = nullptr;
};

#endif // PLAYER_H
