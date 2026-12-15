#ifndef INVENTORYPANEL_H
#define INVENTORYPANEL_H
#include "Player.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <map>
#include <string>

// 背包介面：按 I 打開，整個面板浮在遊戲畫面正中間（後面的世界變暗、暫停）
//
//  ┌──────────────────────────────────────────┐
//  │ [主角圖]   武器 [■]     境界 / 修為        │  ← 上半：角色 + 裝備欄 + 數值
//  │            丹藥 [■]     HP / ATK / DEF    │
//  │ 背包                                      │
//  │ [■][■][■][■][■][■][■][■][■]               │  ← 下半：9×3 物品格
//  │ [■][■][■][■][■][■][■][■][■]               │
//  │ [■][■][■][■][■][■][■][■][■]               │
//  │ 物品名稱 / 說明（滑鼠停在哪格就顯示哪格）    │
//  └──────────────────────────────────────────┘
//
// 面板自己不改玩家資料，只回傳「玩家想做什麼」(PanelAction)，
// 真正的裝備 / 換丹藥由 PlayScene 去做（順便播音效、跳訊息）。

enum class PanelActionType {
    None,
    Close,        // 關掉背包
    UseItem,      // 對背包裡的某個物品按下去：武器 = 裝備、丹藥 = 放進丹藥欄
    UnequipPill,  // 點丹藥欄：把丹藥放回背包
};

struct PanelAction {
    PanelActionType type = PanelActionType::None;
    std::string itemId;   // UseItem 時是哪個物品
};

class InventoryPanel {
public:
    InventoryPanel(int screenW, int screenH);
    ~InventoryPanel();

    // 有 new 出來的圖片，禁止複製（不然兩份物件會 destroy 同一張圖兩次）
    InventoryPanel(const InventoryPanel&) = delete;
    InventoryPanel& operator=(const InventoryPanel&) = delete;

    void open();
    void close() { opened = false; }
    bool isOpen() const { return opened; }

    // 背包開著時，PlayScene 把鍵盤 + 滑鼠事件交給這裡
    PanelAction handleEvent(const ALLEGRO_EVENT& ev, const Player& player);

    // portrait = 備用的主角圖：player_inventroy.png 載入失敗時才用它（可以是 nullptr）
    void draw(const Player& player, const ALLEGRO_FONT* font, const ALLEGRO_FONT* zhFont,
              ALLEGRO_BITMAP* portrait);

    static constexpr int COLS = 9;
    static constexpr int ROWS = 3;

private:
    // 滑鼠 / 選擇框可能指在哪裡
    enum class Spot { None, Grid, Weapon, Pill };

    struct Box { 
        float x, y, w, h; 
    
        bool contains(float px, float py) const; 
    };

    void layout();                                  // 算出每個區塊在螢幕上的位置
    Box gridSlot(int index) const;                  // 第 index 格的位置
    Spot spotAt(float mx, float my, int& index) const;

    void drawSlot(const Box& b, const std::string& itemId, int count, bool highlight,
                  const ALLEGRO_FONT* font) const;
    void drawInfo(const Player& player, const ALLEGRO_FONT* font, const ALLEGRO_FONT* zhFont) const;
    ALLEGRO_BITMAP* icon(const std::string& itemId) const;

    int screenW, screenH;
    bool opened = false;

    int selected = 0;            // 鍵盤選到第幾格（0 ~ COLS*ROWS-1）
    Spot hoverSpot = Spot::None; // 滑鼠目前停在哪
    int hoverIndex = -1;

    Box panel, portraitBox, weaponBox, pillBox, gridArea, infoBox;

    ALLEGRO_BITMAP* slotImg = nullptr;
    ALLEGRO_BITMAP* portraitImg = nullptr;   // 背包專用的主角大圖 player_inventroy.png（192×192）
    // 物品圖示：第一次用到才載入，之後存起來（載入失敗也存 nullptr，避免每幀重讀）
    mutable std::map<std::string, ALLEGRO_BITMAP*> icons;
};

#endif
