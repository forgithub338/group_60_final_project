#ifndef CRAFTINGPANEL_H
#define CRAFTINGPANEL_H
#include "Crafting.h"
#include "Inventory.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <map>
#include <string>
#include <vector>

// 合成介面：站在鍛造台 / 煉丹爐旁邊按 E 打開，跟背包一樣浮在遊戲畫面正中間
//
//  ┌────────────────────────────────────────────────────────┐
//  │ [台子圖] 鍛造台                                          │
//  │ ┌配方列表──────────┐   [材料][材料][材料]  ➜  [成品]     │
//  │ │[■] 採集斧        │    2/3   1/1   0/2                 │
//  │ │[■] 礦鎬          │                                    │
//  │ │[■] 鐵劍     ◀選中│   成品名稱 / 說明                   │
//  │ │[■] 狼牙劍        │          [ 合成 ]                  │
//  │ └─────────────────┘                                    │
//  │ [E] / [ESC] 關閉　↑↓ 選擇　ENTER 合成                    │
//  └────────────────────────────────────────────────────────┘
//
// 跟 InventoryPanel 一樣：面板自己不改背包，只回傳「玩家想做什麼」(CraftAction)，
// 真正扣材料、放成品、播音效、跳訊息都交給 PlayScene。

enum class CraftActionType {
    None,
    Close,   // 關掉合成介面
    Craft,   // 合成 recipeIndex 這個配方
};

struct CraftAction {
    CraftActionType type = CraftActionType::None;
    int recipeIndex = -1;   // Crafting::recipes() 裡的第幾個（「全部配方」的編號，不是列表上的第幾行）
};

class CraftingPanel {
public:
    CraftingPanel(int screenW, int screenH);
    ~CraftingPanel();

    // 有載入圖片，禁止複製（不然兩份物件會 destroy 同一張圖兩次）
    CraftingPanel(const CraftingPanel&) = delete;
    CraftingPanel& operator=(const CraftingPanel&) = delete;

    // 打開：只列出這個台子能做的配方（鍛造台 = 武器 / 工具，煉丹爐 = 丹藥）
    void open(Station station);
    void close() { opened = false; }
    bool isOpen() const { return opened; }

    // 合成成功後 PlayScene 呼叫，讓成品格閃一下
    void flashResult() { flashTimer = 0.35f; }
    void update(double dt) { if (flashTimer > 0) flashTimer -= dt; }

    // 合成介面開著時，PlayScene 把鍵盤 + 滑鼠事件交給這裡
    CraftAction handleEvent(const ALLEGRO_EVENT& ev, const Inventory& inv);

    void draw(const Inventory& inv, const ALLEGRO_FONT* font, const ALLEGRO_FONT* zhFont) const;

private:
    struct Box {
        float x, y, w, h;
        bool contains(float px, float py) const;
    };

    void layout();
    Box rowBox(int row) const;                  // 配方列表第 row 行的位置
    Box inputSlot(int i, int n) const;          // n 個材料裡第 i 個的格子位置
    int rowAt(float mx, float my) const;        // 滑鼠在第幾行（不在列表上 = -1）
    const Recipe* current() const;              // 目前選到的配方（沒有配方 = nullptr）

    void drawFrame() const;
    void drawRecipeList(const Inventory& inv, const ALLEGRO_FONT* zh) const;
    void drawDetail(const Inventory& inv, const ALLEGRO_FONT* font, const ALLEGRO_FONT* zh) const;
    void drawSlotImg(ALLEGRO_BITMAP* img, const Box& b) const;
    void drawIcon(const std::string& itemId, const Box& b) const;
    ALLEGRO_BITMAP* icon(const std::string& itemId) const;

    int screenW, screenH;
    bool opened = false;
    Station station = Station::Forge;

    std::vector<int> visible;   // 這個台子能做的配方，存的是 Crafting::recipes() 的編號
    int selected = 0;           // 選到 visible 的第幾行
    bool hoverButton = false;   // 滑鼠停在「合成」按鈕上
    float flashTimer = 0;

    Box panel, listArea, detailArea, resultBox, arrowBox, buttonBox;

    // 介面圖片（都在 assets/images/uiComponent/，沒載到就用色塊頂替）
    ALLEGRO_BITMAP* slotImg = nullptr;          // 材料格 40×40
    ALLEGRO_BITMAP* resultImg = nullptr;        // 成品格 56×56
    ALLEGRO_BITMAP* rowImg = nullptr;           // 配方列底圖 280×48
    ALLEGRO_BITMAP* arrowImg = nullptr;         // 材料不夠：暗色箭頭
    ALLEGRO_BITMAP* arrowReadyImg = nullptr;    // 材料夠了：金色箭頭
    ALLEGRO_BITMAP* buttonImg = nullptr;        // 按鈕 240×96
    ALLEGRO_BITMAP* buttonHoverImg = nullptr;
    ALLEGRO_BITMAP* stationImg[2] = {};         // 標題旁邊的鍛造台 / 煉丹爐小圖

    // 物品圖示：第一次用到才載入（跟 InventoryPanel 一樣的快取寫法）
    mutable std::map<std::string, ALLEGRO_BITMAP*> icons;
};

#endif // CRAFTINGPANEL_H
