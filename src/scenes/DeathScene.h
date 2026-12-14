#ifndef DEATHSCENE_H
#define DEATHSCENE_H
#include "EndScene.h"
#include "RunStats.h"

// 失敗畫面：主角 HP 歸零時出現
// 死掉時掉 20% 修為，可以選擇回村莊復活繼續玩，或回主選單
class DeathScene : public EndScene {
public:
    DeathScene(const ALLEGRO_FONT* font, const RunStats& stats);

private:
    void activate(int index) override;
    void drawContent() override;

    const RunStats stats;
};


#endif