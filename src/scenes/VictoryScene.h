#ifndef VICTORYSCENE_H
#define VICTORYSCENE_H
#include "EndScene.h"
#include "RunStats.h"

// 勝利畫面：突破到築基期時出現（遊戲目標達成）
// 顯示本局紀錄，可以「再玩一次」（全新一局）或回主選單。
class VictoryScene : public EndScene {
public:
    VictoryScene(const ALLEGRO_FONT* font, const RunStats& stats);

private:
    void activate(int index) override;
    void drawContent() override;

    const RunStats& stats;
};


#endif