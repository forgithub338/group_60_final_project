#ifndef BEAR_H
#define BEAR_H
#include "Character.h"
#include "Text.h"
#include "Inventory.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <vector>

// 鐵甲熊 Boss
// 跟 Monster 分開寫一個類別，因為牠的行為比較多（拍擊、衝撞、硬直）
//
// 狀態機（state machine）：
//   Sleep  -> 主角靠近 -> Chase
//   Chase  -> 夠近 -> Windup（人立起來，預告要拍）-> Swipe（拍下去）-> Chase
//          -> 中距離而且衝撞冷卻好了 -> ChargePrep（蓄力，地上畫紅色預警）-> Charge（直線衝）-> Tired（喘氣，挨打的好時機）-> Chase
//   主角跑太遠 / 死掉 -> Return（走回家、血補滿）-> Sleep
class Bear : public Character {
public:
    Bear(float x, float y);

    void setFrames(ALLEGRO_BITMAP* const* f) { frames = f; }

    void setTarget(Character* c) { target = c; }

    void update(double dt) override;
    void draw(float camX, float camY) const override;

    void drawBossBar(const ALLEGRO_FONT* font, int screenW) const;
    bool inCombat() const;

    std::vector<ItemStack> rollDrops() const;
    int getCultivationReward() const;
    const char* getName() const { return TXT_BOSS_BEAR; }

private:
    enum class State { Sleep, Chase, Windup, Swipe, ChargePrep, Charge, Tired, Return };

    void changeState(State s, float duration = 0);
    void moveToward(float tx, float ty, float spd, double dt);
    float distanceTo(float tx, float ty) const;
    Rect swipeBox() const;
    ALLEGRO_BITMAP* currentFrame(bool& flip) const;

    Character* target = nullptr;
    State state = State::Sleep;
    float stateTimer = 0;
    float chargeCooldown = 0;
    float dirX = 1, dirY = 0;
    bool facingRight = true;
    float moveDX = 0, moveDY = 0;
    bool hitThisAttack = false;
    float animTimer = 0;
    float lastX = 0, lastY = 0;

    float homeX, homeY;
    float respawnTimer = 0;

    ALLEGRO_BITMAP* const* frames = nullptr;

};

#endif