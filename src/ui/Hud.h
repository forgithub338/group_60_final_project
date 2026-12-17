#ifndef HUD_H
#define HUD_H
#include "Player.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <map>
#include <string>

// 遊戲中左上角的玩家狀態列（HUD = Heads-Up Display）
//
//  ┌────────────────────────────────┐
//  │ 練氣一層              [K] 可突破 │  ← 境界 + 狀態提示
//  │ ♥ [██████████░░░░]  85 / 100   │  ← 生命條（數字疊在條上）
//  │ 氣 [████░░░░░░░░░░]  40 / 100   │  ← 修為條（左邊是 icon_qi 靈氣火焰）
//  └────────────────────────────────┘   ← hud_panel.png 360×120
//  [武器][丹藥]  ⚔ 14   ◎ 3            ← 跟背包一樣的格子 + 攻擊 / 防禦
//
// HUD 只負責「畫」，不改玩家資料，所以 draw 收 const Player&。
// 圖片載入失敗時會退回畫色塊，不會當掉。

class Hud {
public:
    Hud();
    ~Hud();

    // 有 new 出來的圖片，禁止複製（不然兩份物件會 destroy 同一張圖兩次）
    Hud(const Hud&) = delete;
    Hud& operator=(const Hud&) = delete;

    // font = 內建英文字型（小字：按鍵提示、數量），zhFont = Cubic 11 中文字型（可能是 nullptr）
    void draw(const Player& player, const ALLEGRO_FONT* font, const ALLEGRO_FONT* zhFont) const;

    // HUD 最下面的 y 座標：其他東西（例如合成清單）可以從這裡往下排，不會蓋到 HUD
    static float bottom();

private:
    // 畫一條有外框的條：frame 是外框圖，fill 是填色圖，ratio 0~1 決定填多少
    void drawBar(float x, float y, ALLEGRO_BITMAP* fill, ALLEGRO_COLOR fallback, float ratio,
                 const std::string& text, const ALLEGRO_FONT* f) const;
    // 畫一個裝備格：有物品畫物品圖示，沒有就畫半透明的剪影 ghost
    void drawSlot(float x, float y, const std::string& itemId, int count, ALLEGRO_BITMAP* ghost,
                  const char* key, const ALLEGRO_FONT* font) const;
    ALLEGRO_BITMAP* icon(const std::string& itemId) const;

    ALLEGRO_BITMAP* panelImg = nullptr;     // hud_panel.png      360×120
    ALLEGRO_BITMAP* barFrameImg = nullptr;  // hud_bar_frame.png  240×24
    ALLEGRO_BITMAP* barHpImg = nullptr;     // hud_bar_hp.png     209×14（畫在外框的 (13,5)）
    ALLEGRO_BITMAP* barQiImg = nullptr;     // hud_bar_qi.png     209×14
    ALLEGRO_BITMAP* iconHpImg = nullptr;    // icon_hp.png        32×32
    ALLEGRO_BITMAP* iconQiImg = nullptr;    // icon_qi.png        32×32（修為條左邊的靈氣火焰）
    ALLEGRO_BITMAP* iconAtkImg = nullptr;   // icon_atk.png       32×32
    ALLEGRO_BITMAP* iconDefImg = nullptr;   // icon_def.png       32×32
    ALLEGRO_BITMAP* slotImg = nullptr;      // slot.png           40×40（放大成 60×60，跟背包一樣）
    ALLEGRO_BITMAP* ghostWeaponImg = nullptr;  // slot_ghost_weapon.png 32×32（空武器格的剪影）
    ALLEGRO_BITMAP* ghostPillImg = nullptr;    // slot_ghost_pill.png   32×32（空丹藥格的剪影）

    // 物品圖示：第一次用到才載入，之後存起來（載入失敗也存 nullptr，避免每幀重讀）
    mutable std::map<std::string, ALLEGRO_BITMAP*> icons;
};

#endif
