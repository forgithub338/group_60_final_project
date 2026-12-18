#ifndef CHEATMODE_H
#define CHEATMODE_H
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>

// ============================================================================
// CheatMode：F1 開關的作弊模式（Demo 用）
//
// 這個類別只負責「記住開關狀態」和「畫右下角的作弊面板」。
// 真正去改主角（補血、加修為、給道具…）的程式在 PlayScene::handleCheatKey，
// 因為那些事情要碰到 player、地圖、訊息列，都是 PlayScene 的東西。
//
// 按鍵：
//   F1  開 / 關作弊模式（關的時候，下面這些鍵都沒反應）
//   1   修為補滿到可以突破
//   2   必定突破（失敗就重來，直到成功）
//   3   生命補滿
//   4   無敵 開 / 關
//   5   兩倍速 開 / 關
//   6   材料包（每種材料 10 個）+ 伐木斧、採礦鎬
//   7   丹藥包（回春丹、聚氣丹各 5）+ 築基丹放進丹藥欄
//   8   傳送到另一張地圖
//   C   修為 +100（原本的作弊鍵，現在也要先按 F1 才有用）
// ============================================================================
class CheatMode {
public:
    bool isOn() const { return on; }
    void toggle() { on = !on; }

    // 無敵、兩倍速的開關狀態（只是記住，面板上顯示「開 / 關」用；
    // 實際效果由 PlayScene 設到 player 身上）
    bool god = false;
    bool fast = false;

    // 在畫面右下角（地圖名稱上方）畫作弊面板；作弊模式關著時什麼都不畫
    void draw(const ALLEGRO_FONT* font, int screenW, int screenH) const;

private:
    bool on = false;
};

#endif
