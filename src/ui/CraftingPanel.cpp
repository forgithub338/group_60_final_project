#include "CraftingPanel.h"
#include "ItemDB.h"
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <cstdio>
#include <string>

namespace {
    // ---- 尺寸（想調大小改這裡就好）----
    constexpr float PAD = 20;        // 面板內邊距
    constexpr float TITLE_H = 48;    // 標題列高度
    constexpr float ROW_W = 280;     // 配方列寬（recipe_row.png 原尺寸）
    constexpr float ROW_H = 48;
    constexpr float ROW_GAP = 8;
    constexpr int   MAX_ROWS = 4;    // 一個台子最多幾個配方（鍛造台 4 個）
    constexpr float DETAIL_W = 420;  // 右邊「材料 ➜ 成品」區的寬度
    constexpr float SLOT = 60;       // 材料格：slot.png 40×40 放大 1.5 倍（跟背包一樣大）
    constexpr float GAP = 16;      // 材料格之間留寬一點，三個字的材料名才不會黏在一起
    constexpr float RESULT = 72;     // 成品格：slot_result.png 56×56 放大一點，比材料格大
    constexpr float ARROW_W = 48, ARROW_H = 32;
    constexpr float BUTTON_W = 150, BUTTON_H = 60;   // button.png 240×96 縮小
    constexpr float LINE = 26;       // 中文字一行的高度（Cubic 11 是 22px）
    constexpr float DETAIL_H = 292;  // 右邊區塊的高度（材料 + 說明 + 按鈕）

    // ---- 顏色：跟 InventoryPanel 同一套（木頭棕 + 青綠 + 金）----
    ALLEGRO_COLOR colDim()   { return al_map_rgba(0, 0, 0, 150); }
    ALLEGRO_COLOR colPanel() { return al_map_rgba(46, 32, 24, 240); }
    ALLEGRO_COLOR colOuter() { return al_map_rgb(22, 14, 10); }
    ALLEGRO_COLOR colTeal()  { return al_map_rgb(78, 150, 128); }
    ALLEGRO_COLOR colGold()  { return al_map_rgb(232, 190, 90); }
    ALLEGRO_COLOR colText()  { return al_map_rgb(240, 232, 214); }
    ALLEGRO_COLOR colGray()  { return al_map_rgb(165, 150, 130); }
    ALLEGRO_COLOR colInner() { return al_map_rgba(20, 13, 10, 200); }
    ALLEGRO_COLOR colOk()    { return al_map_rgb(150, 230, 150); }   // 材料夠
    ALLEGRO_COLOR colLack()  { return al_map_rgb(255, 120, 110); }   // 材料不夠

    ALLEGRO_COLOR typeColor(ItemType t) {
        switch (t) {
            case ItemType::Weapon: return al_map_rgb(255, 170, 120);
            case ItemType::Pill:   return al_map_rgb(150, 230, 170);
            case ItemType::Tool:   return al_map_rgb(150, 200, 255);
            default:               return colText();
        }
    }

    // 成品的效果說明（從 ItemDB 的數值產生）
    std::string describe(const ItemInfo& item) {
        char buf[96];
        std::string id = item.id;
        switch (item.type) {
            case ItemType::Weapon:
                std::snprintf(buf, sizeof(buf), "攻擊 +%d", item.atkBonus);
                return std::string(buf) + (item.cooldownScale < 1.0f ? "，出手更快" : "");
            case ItemType::Tool:
                if (id == "axe") return "放在背包裡，砍樹速度變兩倍";
                if (id == "pickaxe") return "放在背包裡，才挖得動靈石礦";
                return "採集工具";
            case ItemType::Pill:
                if (id == "foundation_pill") return "練氣三層服用，下次突破成功率 80%";
                if (item.heal > 0) { std::snprintf(buf, sizeof(buf), "回復 %d 點生命", item.heal); return buf; }
                if (item.cultivation > 0) { std::snprintf(buf, sizeof(buf), "修為 +%d", item.cultivation); return buf; }
                return "";
            default:
                return "素材";
        }
    }

    // 物品中文名（ItemDB 沒登記就直接用 id）
    std::string nameOf(const std::string& id) {
        const ItemInfo* item = ItemDB::find(id);
        return item ? item->name : id;
    }

    const ALLEGRO_FONT* pick(const ALLEGRO_FONT* zh, const ALLEGRO_FONT* fallback) {
        return zh ? zh : fallback;
    }

    void shadowText(const ALLEGRO_FONT* f, ALLEGRO_COLOR c, float x, float y, int flags, const std::string& s) {
        al_draw_text(f, al_map_rgba(0, 0, 0, 180), x + 2, y + 2, flags, s.c_str());
        al_draw_text(f, c, x, y, flags, s.c_str());
    }

    // 整張圖縮放到 (x, y, w, h)
    void drawStretched(ALLEGRO_BITMAP* img, float x, float y, float w, float h) {
        al_draw_scaled_bitmap(img, 0, 0, al_get_bitmap_width(img), al_get_bitmap_height(img), x, y, w, h, 0);
    }

    // 載入一張介面圖，失敗就印出來（回傳 nullptr，畫的時候會用色塊頂替）
    ALLEGRO_BITMAP* loadUi(const char* name) {
        std::string path = std::string("assets/images/uiComponent/") + name;
        ALLEGRO_BITMAP* bmp = al_load_bitmap(path.c_str());
        if (!bmp) std::fprintf(stderr, "CraftingPanel: can't load %s\n", path.c_str());
        return bmp;
    }
}

bool CraftingPanel::Box::contains(float px, float py) const {
    return px >= x && px < x + w && py >= y && py < y + h;
}

CraftingPanel::CraftingPanel(int screenW, int screenH) : screenW(screenW), screenH(screenH) {
    slotImg        = loadUi("slot.png");
    resultImg      = loadUi("slot_result.png");
    rowImg         = loadUi("recipe_row.png");
    arrowImg       = loadUi("craft_arrow.png");
    arrowReadyImg  = loadUi("craft_arrow_ready.png");
    buttonImg      = loadUi("button.png");
    buttonHoverImg = loadUi("button_hover.png");
    // 標題旁的小圖直接借地圖上的鍛造台 / 煉丹爐
    stationImg[0] = al_load_bitmap("assets/images/mapObject/forge.png");
    stationImg[1] = al_load_bitmap("assets/images/mapObject/furnace.png");
    layout();
}

CraftingPanel::~CraftingPanel() {
    ALLEGRO_BITMAP* imgs[] = { slotImg, resultImg, rowImg, arrowImg, arrowReadyImg,
                               buttonImg, buttonHoverImg, stationImg[0], stationImg[1] };
    for (ALLEGRO_BITMAP* b : imgs) if (b) al_destroy_bitmap(b);
    for (auto& [id, bmp] : icons) if (bmp) al_destroy_bitmap(bmp);
}

void CraftingPanel::layout() {
    float listH = MAX_ROWS * ROW_H + (MAX_ROWS - 1) * ROW_GAP;
    float bodyH = listH > DETAIL_H ? listH : DETAIL_H;
    float w = PAD + ROW_W + 24 + DETAIL_W + PAD;
    float h = PAD + TITLE_H + bodyH + 40;          // 40：最下面的操作提示
    panel = { (screenW - w) / 2, (screenH - h) / 2, w, h };

    float top = panel.y + PAD + TITLE_H;
    listArea   = { panel.x + PAD, top, ROW_W, listH };
    detailArea = { listArea.x + ROW_W + 24, top, DETAIL_W, DETAIL_H };

    // 成品格在右邊，箭頭在它左邊，材料格再往左排（見 inputSlot）
    resultBox = { detailArea.x + DETAIL_W - RESULT - 8, top + 10, RESULT, RESULT };
    arrowBox  = { resultBox.x - 14 - ARROW_W, top + 10 + (RESULT - ARROW_H) / 2, ARROW_W, ARROW_H };
    buttonBox = { detailArea.x + (DETAIL_W - BUTTON_W) / 2, detailArea.y + DETAIL_H - BUTTON_H, BUTTON_W, BUTTON_H };
}

CraftingPanel::Box CraftingPanel::rowBox(int row) const {
    return { listArea.x, listArea.y + row * (ROW_H + ROW_GAP), ROW_W, ROW_H };
}

// 材料格「靠右」排在箭頭左邊：材料只有 1 個時也會貼著箭頭，不會孤零零在最左邊
CraftingPanel::Box CraftingPanel::inputSlot(int i, int n) const {
    float blockW = n * SLOT + (n - 1) * GAP;
    float startX = arrowBox.x - 14 - blockW;
    return { startX + i * (SLOT + GAP), resultBox.y + (RESULT - SLOT) / 2, SLOT, SLOT };
}

int CraftingPanel::rowAt(float mx, float my) const {
    for (int i = 0; i < (int)visible.size(); i++)
        if (rowBox(i).contains(mx, my)) return i;
    return -1;
}

const Recipe* CraftingPanel::current() const {
    if (visible.empty()) return nullptr;
    return &Crafting::recipes()[visible[selected]];
}

void CraftingPanel::open(Station s) {
    opened = true;
    station = s;
    flashTimer = 0;

    // 從全部配方裡挑出「這個台子」的
    visible.clear();
    const std::vector<Recipe>& all = Crafting::recipes();
    for (int i = 0; i < (int)all.size(); i++)
        if (all[i].station == s) visible.push_back(i);
    if ((int)visible.size() > MAX_ROWS)   // 配方加太多會超出面板，提醒自己改 MAX_ROWS
        std::fprintf(stderr, "CraftingPanel: %d recipes > MAX_ROWS\n", (int)visible.size());

    if (selected >= (int)visible.size()) selected = 0;

    // 打開的瞬間滑鼠可能已經停在某一行或按鈕上
    ALLEGRO_MOUSE_STATE ms;
    al_get_mouse_state(&ms);
    int row = rowAt(ms.x, ms.y);
    if (row >= 0) selected = row;
    hoverButton = buttonBox.contains(ms.x, ms.y);
}

CraftAction CraftingPanel::handleEvent(const ALLEGRO_EVENT& ev, const Inventory& inv) {
    (void)inv;   // 目前用不到（材料夠不夠交給 PlayScene 判斷），留著以後要用
    CraftAction action;
    int n = (int)visible.size();

    switch (ev.type) {
        case ALLEGRO_EVENT_KEY_DOWN:
            switch (ev.keyboard.keycode) {
                case ALLEGRO_KEY_E:        // 再按一次 E 關掉（跟打開同一個鍵）
                case ALLEGRO_KEY_R:
                case ALLEGRO_KEY_ESCAPE:
                    action.type = CraftActionType::Close;
                    break;
                case ALLEGRO_KEY_UP:
                case ALLEGRO_KEY_W:
                    if (selected > 0) selected--;
                    break;
                case ALLEGRO_KEY_DOWN:
                case ALLEGRO_KEY_S:
                    if (selected + 1 < n) selected++;
                    break;
                case ALLEGRO_KEY_ENTER:
                case ALLEGRO_KEY_SPACE:
                    if (n > 0) { action.type = CraftActionType::Craft; action.recipeIndex = visible[selected]; }
                    break;
            }
            break;

        case ALLEGRO_EVENT_MOUSE_AXES: {
            int row = rowAt(ev.mouse.x, ev.mouse.y);
            if (row >= 0) selected = row;           // 滑鼠停在哪一行就選哪一行
            hoverButton = buttonBox.contains(ev.mouse.x, ev.mouse.y);
            break;
        }

        case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN: {
            if (ev.mouse.button != 1) break;        // 1 = 左鍵
            int row = rowAt(ev.mouse.x, ev.mouse.y);
            if (row >= 0) {
                selected = row;
            } else if (n > 0 && (buttonBox.contains(ev.mouse.x, ev.mouse.y) ||
                                 resultBox.contains(ev.mouse.x, ev.mouse.y))) {
                // 點「合成」按鈕或直接點成品格都算合成
                action.type = CraftActionType::Craft;
                action.recipeIndex = visible[selected];
            }
            break;
        }
    }
    return action;
}

ALLEGRO_BITMAP* CraftingPanel::icon(const std::string& itemId) const {
    auto it = icons.find(itemId);
    if (it != icons.end()) return it->second;
    // 圖示檔名 = 物品 id（跟背包用同一批圖）
    ALLEGRO_BITMAP* bmp = al_load_bitmap(("assets/images/item/" + itemId + ".png").c_str());
    if (!bmp) std::fprintf(stderr, "CraftingPanel: no icon for %s\n", itemId.c_str());
    icons[itemId] = bmp;
    return bmp;
}

// 畫格子底圖（沒有圖就畫深色方塊 + 青綠框）
void CraftingPanel::drawSlotImg(ALLEGRO_BITMAP* img, const Box& b) const {
    if (img) drawStretched(img, b.x, b.y, b.w, b.h);
    else {
        al_draw_filled_rectangle(b.x, b.y, b.x + b.w, b.y + b.h, colInner());
        al_draw_rectangle(b.x + 1, b.y + 1, b.x + b.w - 1, b.y + b.h - 1, colTeal(), 2);
    }
}

// 物品圖示 32×32 原尺寸畫在格子正中間（不縮放，像素才清楚）
void CraftingPanel::drawIcon(const std::string& itemId, const Box& b) const {
    if (ALLEGRO_BITMAP* bmp = icon(itemId)) {
        float iw = al_get_bitmap_width(bmp), ih = al_get_bitmap_height(bmp);
        al_draw_bitmap(bmp, (int)(b.x + (b.w - iw) / 2), (int)(b.y + (b.h - ih) / 2), 0);
    } else {
        al_draw_filled_rectangle(b.x + b.w / 2 - 12, b.y + b.h / 2 - 12, b.x + b.w / 2 + 12, b.y + b.h / 2 + 12,
                                 al_map_rgb(150, 110, 80));
    }
}

void CraftingPanel::drawFrame() const {
    // 後面的遊戲畫面變暗 + 面板本體（跟背包同一個樣式）
    al_draw_filled_rectangle(0, 0, screenW, screenH, colDim());
    float x1 = panel.x, y1 = panel.y, x2 = panel.x + panel.w, y2 = panel.y + panel.h;
    al_draw_filled_rectangle(x1, y1, x2, y2, colPanel());
    al_draw_rectangle(x1, y1, x2, y2, colOuter(), 6);
    al_draw_rectangle(x1 + 6, y1 + 6, x2 - 6, y2 - 6, colTeal(), 2);
    const float C = 8;
    float cx[2] = { x1 + 2, x2 - 2 - C }, cy[2] = { y1 + 2, y2 - 2 - C };
    for (float px : cx) for (float py : cy) al_draw_filled_rectangle(px, py, px + C, py + C, colGold());
}

void CraftingPanel::drawRecipeList(const Inventory& inv, const ALLEGRO_FONT* zh) const {
    const std::vector<Recipe>& all = Crafting::recipes();
    float lineH = al_get_font_line_height(zh);

    for (int i = 0; i < (int)visible.size(); i++) {
        const Recipe& r = all[visible[i]];
        Box b = rowBox(i);
        bool can = Crafting::canCraft(inv, r);

        // 1. 底圖
        if (rowImg) drawStretched(rowImg, b.x, b.y, b.w, b.h);
        else al_draw_filled_rectangle(b.x, b.y, b.x + b.w, b.y + b.h, colInner());

        // 2. 成品小圖示 + 名字（材料不夠就灰字）
        Box iconBox = { b.x + 10, b.y, 40, b.h };
        drawIcon(r.resultId, iconBox);
        float ty = b.y + (b.h - lineH) / 2;
        shadowText(zh, can ? colText() : colGray(), b.x + 58, ty, 0, nameOf(r.resultId));

        // 3. 右邊小字：材料夠就寫「可合成」
        if (can) shadowText(zh, colOk(), b.x + b.w - 16, ty, ALLEGRO_ALIGN_RIGHT, "可合成");

        // 4. 選到的那行畫金框
        if (i == selected)
            al_draw_rectangle(b.x + 1, b.y + 1, b.x + b.w - 1, b.y + b.h - 1, colGold(), 3);
    }
}

void CraftingPanel::drawDetail(const Inventory& inv, const ALLEGRO_FONT* font, const ALLEGRO_FONT* zh) const {
    (void)font;
    const Recipe* r = current();
    if (!r) {
        shadowText(zh, colGray(), detailArea.x + 8, detailArea.y + 8, 0, "這裡沒有可以做的東西");
        return;
    }
    bool can = Crafting::canCraft(inv, *r);
    int n = (int)r->inputs.size();

    // ---- 1. 材料格：圖示 + 名字 + 「有幾個 / 要幾個」----
    for (int i = 0; i < n; i++) {
        const ItemStack& need = r->inputs[i];
        Box b = inputSlot(i, n);
        drawSlotImg(slotImg, b);
        drawIcon(need.itemId, b);

        int have = inv.count(need.itemId);
        bool enough = have >= need.count;
        float cx = b.x + b.w / 2;
        shadowText(zh, colText(), cx, b.y + b.h + 4, ALLEGRO_ALIGN_CENTRE, nameOf(need.itemId));
        std::string cnt = std::to_string(have) + "/" + std::to_string(need.count);
        shadowText(zh, enough ? colOk() : colLack(), cx, b.y + b.h + 4 + LINE, ALLEGRO_ALIGN_CENTRE, cnt);
    }

    // ---- 2. 箭頭：材料夠就換成金色的 ----
    ALLEGRO_BITMAP* arrow = can ? arrowReadyImg : arrowImg;
    if (arrow) al_draw_bitmap(arrow, arrowBox.x, arrowBox.y, 0);
    else shadowText(zh, can ? colGold() : colGray(), arrowBox.x + ARROW_W / 2, arrowBox.y, ALLEGRO_ALIGN_CENTRE, "→");

    // ---- 3. 成品格（材料不夠時圖示畫半透明，看得出「還做不出來」）----
    drawSlotImg(resultImg, resultBox);
    if (ALLEGRO_BITMAP* bmp = icon(r->resultId)) {
        float iw = al_get_bitmap_width(bmp), ih = al_get_bitmap_height(bmp);
        // 成品圖示放大 1.5 倍（32 → 48），比材料顯眼
        float w = iw * 1.5f, h = ih * 1.5f;
        // 預乘 alpha：半透明要 r=g=b=a 一起調小
        ALLEGRO_COLOR tint = can ? al_map_rgba(255, 255, 255, 255) : al_map_rgba(110, 110, 110, 110);
        al_draw_tinted_scaled_bitmap(bmp, tint, 0, 0, iw, ih,
                                     (int)(resultBox.x + (RESULT - w) / 2), (int)(resultBox.y + (RESULT - h) / 2), w, h, 0);
    }
    if (r->resultCount > 1)
        shadowText(zh, colText(), resultBox.x + RESULT - 6, resultBox.y + RESULT - LINE, ALLEGRO_ALIGN_RIGHT,
                   std::to_string(r->resultCount));
    if (flashTimer > 0) {   // 剛合成成功：成品格閃一下白光
        int a = (int)(flashTimer / 0.35f * 120);
        al_draw_filled_rectangle(resultBox.x, resultBox.y, resultBox.x + RESULT, resultBox.y + RESULT,
                                 al_map_rgba(a, a, a, a));
    }

    // ---- 4. 成品名稱 + 說明 + 背包裡已經有幾個 ----
    float ty = resultBox.y + SLOT + 4 + LINE * 2 + 18;   // 排在材料的名字 / 數量下面
    const ItemInfo* info = ItemDB::find(r->resultId);
    shadowText(zh, info ? typeColor(info->type) : colText(), detailArea.x + 8, ty, 0, nameOf(r->resultId));
    std::string owned = "背包裡有 " + std::to_string(inv.count(r->resultId)) + " 個";
    shadowText(zh, colGray(), detailArea.x + DETAIL_W - 8, ty, ALLEGRO_ALIGN_RIGHT, owned);
    if (info) shadowText(zh, colText(), detailArea.x + 8, ty + LINE, 0, describe(*info));

    // ---- 5. 合成按鈕：材料不夠就變暗、字改成「材料不足」----
    const Box& bb = buttonBox;
    ALLEGRO_BITMAP* btn = (hoverButton && can && buttonHoverImg) ? buttonHoverImg : buttonImg;
    if (btn) {
        ALLEGRO_COLOR tint = can ? al_map_rgba(255, 255, 255, 255) : al_map_rgba(130, 130, 130, 255);
        al_draw_tinted_scaled_bitmap(btn, tint, 0, 0, al_get_bitmap_width(btn), al_get_bitmap_height(btn),
                                     bb.x, bb.y, bb.w, bb.h, 0);
    } else {
        al_draw_filled_rounded_rectangle(bb.x, bb.y, bb.x + bb.w, bb.y + bb.h, 8, 8,
                                         can ? al_map_rgb(90, 60, 40) : al_map_rgb(60, 50, 45));
        al_draw_rounded_rectangle(bb.x, bb.y, bb.x + bb.w, bb.y + bb.h, 8, 8, colGold(), 2);
    }
    float lineH = al_get_font_line_height(zh);
    shadowText(zh, can ? colGold() : colGray(), bb.x + bb.w / 2, bb.y + (bb.h - lineH) / 2,
               ALLEGRO_ALIGN_CENTRE, can ? "合成" : "材料不足");
}

void CraftingPanel::draw(const Inventory& inv, const ALLEGRO_FONT* font, const ALLEGRO_FONT* zhFont) const {
    if (!opened) return;
    const ALLEGRO_FONT* zh = pick(zhFont, font);

    drawFrame();

    // ---- 標題：台子小圖 + 名字 ----
    int s = (station == Station::Forge) ? 0 : 1;
    float tx = panel.x + PAD, ty = panel.y + PAD - 4;
    if (stationImg[s]) {
        drawStretched(stationImg[s], tx, ty - 4, 40, 40);
        tx += 48;
    }
    const char* title = (station == Station::Forge) ? "鍛造台" : "煉丹爐";
    const char* sub = (station == Station::Forge) ? "打造武器與工具" : "煉製丹藥";
    shadowText(zh, colGold(), tx, ty + 4, 0, title);
    shadowText(zh, colGray(), tx + al_get_text_width(zh, title) + 16, ty + 4, 0, sub);

    drawRecipeList(inv, zh);
    drawDetail(inv, font, zh);

    shadowText(zh, colGray(), panel.x + panel.w / 2, panel.y + panel.h - 36, ALLEGRO_ALIGN_CENTRE,
               "[E] / [ESC] 關閉　↑↓ 選配方　ENTER 或點按鈕：合成");
}
