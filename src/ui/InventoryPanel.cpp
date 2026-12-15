#include "InventoryPanel.h"
#include "ItemDB.h"
#include "UiText.h"
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <cstdio>
#include <string>

namespace {
    // ---- 尺寸（想調大小改這裡就好）----
    constexpr float SLOT = 60;       // 一格畫多大：slot.png 是 40×40，放大 1.5 倍
    constexpr float GAP = 4;         // 格子之間的空隙
    constexpr float PAD = 20;        // 面板內邊距
    constexpr float TOP_H = 200;     // 上半部（角色 / 裝備 / 數值）高度，要放得下 192 高的主角圖
    constexpr float PORTRAIT_W = 130;
    constexpr float PORTRAIT_SCALE = 4;  // 備用主角圖 48×48 放大 4 倍（只有大圖載入失敗時才用）
    constexpr float INFO_H = 66;     // 物品說明區高度
    constexpr float LINE = 26;       // 中文字一行的高度（Cubic 11 是 22px）

    // ---- 顏色：跟 slot.png 一樣的木頭棕 + 青綠邊，不用 Minecraft 的灰色 ----
    ALLEGRO_COLOR colDim()     { return al_map_rgba(0, 0, 0, 150); }       // 背景變暗
    ALLEGRO_COLOR colPanel()   { return al_map_rgba(46, 32, 24, 240); }    // 面板底色
    ALLEGRO_COLOR colOuter()   { return al_map_rgb(22, 14, 10); }          // 外框
    ALLEGRO_COLOR colTeal()    { return al_map_rgb(78, 150, 128); }        // 內框青綠
    ALLEGRO_COLOR colGold()    { return al_map_rgb(232, 190, 90); }        // 標題、選擇框
    ALLEGRO_COLOR colText()    { return al_map_rgb(240, 232, 214); }
    ALLEGRO_COLOR colGray()    { return al_map_rgb(165, 150, 130); }
    ALLEGRO_COLOR colInner()   { return al_map_rgba(20, 13, 10, 200); }    // 凹下去的區塊

    // 依種類給物品名稱不同顏色
    ALLEGRO_COLOR typeColor(ItemType t) {
        switch (t) {
            case ItemType::Weapon: return al_map_rgb(255, 170, 120);
            case ItemType::Pill:   return al_map_rgb(150, 230, 170);
            case ItemType::Tool:   return al_map_rgb(150, 200, 255);
            default:               return al_map_rgb(240, 232, 214);
        }
    }

    const char* typeName(ItemType t) {
        switch (t) {
            case ItemType::Weapon: return "武器";
            case ItemType::Pill:   return "丹藥";
            case ItemType::Tool:   return "工具";
            default:               return "素材";
        }
    }

    // 物品說明：從 ItemDB 的數值自動產生，新增物品不用另外寫
    std::string describe(const ItemInfo& item) {
        char buf[128];
        std::string id = item.id;
        switch (item.type) {
            case ItemType::Weapon:
                std::snprintf(buf, sizeof(buf), "攻擊 +%d", item.atkBonus);
                return std::string(buf) + (item.cooldownScale < 1.0f ? "，出手更快" : "");
            case ItemType::Pill:
                if (id == "foundation_pill") return "練氣三層服用，下次突破成功率提升到 80%";
                if (item.heal > 0) { std::snprintf(buf, sizeof(buf), "回復 %d 點生命", item.heal); return buf; }
                if (item.cultivation > 0) { std::snprintf(buf, sizeof(buf), "修為 +%d", item.cultivation); return buf; }
                return "";
            case ItemType::Tool:
                if (id == "axe") return "放在背包裡，砍樹速度變兩倍";
                if (id == "pickaxe") return "放在背包裡，才挖得動靈石礦";
                return "採集工具";
            default:
                return "合成用素材（鍛造台 / 煉丹爐）";
        }
    }

    // 有中文字型就用中文字型，沒有就退回內建字型（中文會變方塊，但不會當掉）
    const ALLEGRO_FONT* pick(const ALLEGRO_FONT* zh, const ALLEGRO_FONT* fallback) {
        return zh ? zh : fallback;
    }

    // 畫有陰影的文字
    void shadowText(const ALLEGRO_FONT* f, ALLEGRO_COLOR c, float x, float y, int flags, const std::string& s) {
        al_draw_text(f, al_map_rgba(0, 0, 0, 180), x + 2, y + 2, flags, s.c_str());
        al_draw_text(f, c, x, y, flags, s.c_str());
    }
}

bool InventoryPanel::Box::contains(float px, float py) const {
    return px >= x && px < x + w && py >= y && py < y + h;
}

InventoryPanel::InventoryPanel(int screenW, int screenH) : screenW(screenW), screenH(screenH) {
    slotImg = al_load_bitmap("assets/images/uiComponent/slot.png");
    if (!slotImg) std::fprintf(stderr, "InventoryPanel: can't load slot.png, using plain boxes\n");
    portraitImg = al_load_bitmap("assets/images/player/player_inventroy.png");
    if (!portraitImg) std::fprintf(stderr, "InventoryPanel: can't load player_inventroy.png, using walk sprite\n");
    layout();
}

InventoryPanel::~InventoryPanel() {
    if (slotImg) al_destroy_bitmap(slotImg);
    if (portraitImg) al_destroy_bitmap(portraitImg);
    for (auto& [id, bmp] : icons) if (bmp) al_destroy_bitmap(bmp);
}

void InventoryPanel::layout() {
    float gridW = COLS * SLOT + (COLS - 1) * GAP;
    float gridH = ROWS * SLOT + (ROWS - 1) * GAP;

    float w = gridW + PAD * 2;
    // 上半部 + 「背包」標題 + 格子 + 說明 + 最下面的操作提示
    float h = PAD + TOP_H + 12 + 30 + gridH + 10 + INFO_H + 30 + 10;
    panel = { (screenW - w) / 2, (screenH - h) / 2, w, h };

    float top = panel.y + PAD;
    portraitBox = { panel.x + PAD, top, PORTRAIT_W, TOP_H };

    float equipX = portraitBox.x + PORTRAIT_W + 24;
    weaponBox = { equipX, top + 8, SLOT, SLOT };
    pillBox   = { equipX, top + 8 + SLOT + 14, SLOT, SLOT };

    gridArea = { panel.x + PAD, top + TOP_H + 12 + 30, gridW, gridH };
    infoBox  = { panel.x + PAD, gridArea.y + gridH + 10, gridW, INFO_H };
}

InventoryPanel::Box InventoryPanel::gridSlot(int index) const {
    int col = index % COLS, row = index / COLS;
    return { gridArea.x + col * (SLOT + GAP), gridArea.y + row * (SLOT + GAP), SLOT, SLOT };
}

InventoryPanel::Spot InventoryPanel::spotAt(float mx, float my, int& index) const {
    index = -1;
    if (weaponBox.contains(mx, my)) return Spot::Weapon;
    if (pillBox.contains(mx, my)) return Spot::Pill;
    for (int i = 0; i < COLS * ROWS; i++) {
        if (gridSlot(i).contains(mx, my)) { index = i; return Spot::Grid; }
    }
    return Spot::None;
}

void InventoryPanel::open() {
    opened = true;
    // 打開的瞬間滑鼠可能已經停在某一格上，先算一次
    ALLEGRO_MOUSE_STATE ms;
    al_get_mouse_state(&ms);
    hoverSpot = spotAt(ms.x, ms.y, hoverIndex);
    if (hoverSpot == Spot::Grid) selected = hoverIndex;
}

PanelAction InventoryPanel::handleEvent(const ALLEGRO_EVENT& ev, const Player& player) {
    PanelAction action;
    const Inventory& inv = player.getInventory();

    switch (ev.type) {
        case ALLEGRO_EVENT_KEY_DOWN:
            switch (ev.keyboard.keycode) {
                case ALLEGRO_KEY_I:
                case ALLEGRO_KEY_ESCAPE:
                    action.type = PanelActionType::Close;
                    break;
                // 方向鍵在 9×3 的格子裡移動，碰到邊就停住
                case ALLEGRO_KEY_LEFT:  
                case ALLEGRO_KEY_A:       
                    if (selected % COLS > 0) selected--; 
                    break;
                case ALLEGRO_KEY_RIGHT: 
                case ALLEGRO_KEY_D:
                    if (selected % COLS < COLS - 1) selected++; 
                    break;
                case ALLEGRO_KEY_UP:
                case ALLEGRO_KEY_W:    
                    if (selected >= COLS) selected -= COLS; 
                    break;
                case ALLEGRO_KEY_DOWN:
                case ALLEGRO_KEY_S:
                    if (selected + COLS < COLS * ROWS) selected += COLS; 
                    break;
                case ALLEGRO_KEY_ENTER:
                case ALLEGRO_KEY_SPACE: {
                    std::string id = inv.idAt(selected);
                    if (!id.empty()) { action.type = PanelActionType::UseItem; action.itemId = id; }
                    break;
                }
            }
            // 用鍵盤時就不顯示滑鼠停的那格，說明區改看鍵盤選的
            if (action.type == PanelActionType::None) hoverSpot = Spot::None;
            break;

        case ALLEGRO_EVENT_MOUSE_AXES:
            hoverSpot = spotAt(ev.mouse.x, ev.mouse.y, hoverIndex);
            if (hoverSpot == Spot::Grid) selected = hoverIndex;
            break;
        case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN: {
            if (ev.mouse.button != 1) break;   // 1 = 左鍵
            int index;
            Spot s = spotAt(ev.mouse.x, ev.mouse.y, index);
            if (s == Spot::Grid) {
                selected = index;              // 點到哪格，鍵盤選擇框也跟過去
                std::string id = inv.idAt(index);
                if (!id.empty()) { 
                    action.type = PanelActionType::UseItem; 
                    action.itemId = id; 
                }
            } else if (s == Spot::Pill && player.getPillSlot().count > 0) {
                action.type = PanelActionType::UnequipPill;
            }
            break;
        }
    }
    return action;
}

ALLEGRO_BITMAP* InventoryPanel::icon(const std::string& itemId) const {
    auto it = icons.find(itemId);
    if (it != icons.end()) return it->second;

    // 圖示檔名 = 物品 id，例如 heal_pill -> assets/images/item/heal_pill.png
    ALLEGRO_BITMAP* bmp = al_load_bitmap(("assets/images/item/" + itemId + ".png").c_str());
    if (!bmp) std::fprintf(stderr, "InventoryPanel: no icon for %s\n", itemId.c_str());
    icons[itemId] = bmp;
    return bmp;
}

void InventoryPanel::drawSlot(const Box& b, const std::string& itemId, int count, bool highlight,
                              const ALLEGRO_FONT* font) const {
    // 1. 格子底圖（slot.png 放大到 SLOT×SLOT）
    if (slotImg) {
        al_draw_scaled_bitmap(slotImg, 0, 0, al_get_bitmap_width(slotImg), al_get_bitmap_height(slotImg),
                              b.x, b.y, b.w, b.h, 0);
    } else {
        al_draw_filled_rectangle(b.x, b.y, b.x + b.w, b.y + b.h, colInner());
        al_draw_rectangle(b.x + 1, b.y + 1, b.x + b.w - 1, b.y + b.h - 1, colTeal(), 2);
    }

    // 2. 滑鼠停在上面：格子中間亮一點
    if (highlight) {
        // 注意：Allegro 預設的混色是「預乘 alpha」，半透明的白要寫成 (45,45,45,45)，
        // 寫 (255,255,255,45) 會變成整塊全白
        al_draw_filled_rectangle(b.x + 10, b.y + 10, b.x + b.w - 10, b.y + b.h - 10,
                                 al_map_rgba(45, 45, 45, 45));
    }

    if (itemId.empty()) return;

    // 3. 物品圖示（32×32 原尺寸置中，像素才不會糊）
    if (ALLEGRO_BITMAP* bmp = icon(itemId)) {
        float iw = al_get_bitmap_width(bmp), ih = al_get_bitmap_height(bmp);
        al_draw_bitmap(bmp, (int)(b.x + (b.w - iw) / 2), (int)(b.y + (b.h - ih) / 2), 0);
    } else {
        // 沒有圖就畫個色塊頂替
        al_draw_filled_rectangle(b.x + 18, b.y + 18, b.x + b.w - 18, b.y + b.h - 18, al_map_rgb(150, 110, 80));
    }

    // 4. 數量：超過 1 個才顯示，放在右下角（內建 8px 字型放大 2 倍）
    if (count > 1) {
        std::string n = std::to_string(count);
        drawTextScaled(font, colText(), b.x + b.w - 8, b.y + b.h - 24, 2, ALLEGRO_ALIGN_RIGHT, n.c_str());
    }
}

void InventoryPanel::drawInfo(const Player& player, const ALLEGRO_FONT* font, const ALLEGRO_FONT* zhFont) const {
    const ALLEGRO_FONT* zh = pick(zhFont, font);
    const Inventory& inv = player.getInventory();
    float x = infoBox.x + 12, y = infoBox.y + 8;

    al_draw_filled_rectangle(infoBox.x, infoBox.y, infoBox.x + infoBox.w, infoBox.y + infoBox.h, colInner());

    // 要說明哪個物品：滑鼠停的那格優先，沒有的話看鍵盤選的那格
    std::string id;
    std::string hint;
    if (hoverSpot == Spot::Weapon) {
        id = player.getWeapon();
        hint = "裝備中（點背包裡別的武器就會換掉）";
    } else if (hoverSpot == Spot::Pill) {
        id = player.getPillSlot().itemId;
        hint = id.empty() ? "" : "[X] 服用　左鍵：放回背包";
        if (id.empty()) {
            shadowText(zh, colGray(), x, y, 0, "丹藥欄是空的：點背包裡的丹藥放進來，之後按 [X] 服用");
            return;
        }
    } else {
        id = inv.idAt(selected);
    }

    if (id.empty()) {
        shadowText(zh, colGray(), x, y, 0, "滑鼠移到物品上看說明");
        return;
    }

    const ItemInfo* item = ItemDB::find(id);
    if (!item) {   // ItemDB 沒登記的物品：只顯示 id
        shadowText(zh, colText(), x, y, 0, id);
        return;
    }

    // 第一行：名稱（依種類上色）＋ 右邊寫種類
    shadowText(zh, typeColor(item->type), x, y, 0, item->name);
    shadowText(zh, colGray(), infoBox.x + infoBox.w - 12, y, ALLEGRO_ALIGN_RIGHT, typeName(item->type));

    // 第二行：效果說明 ＋ 操作提示
    if (hint.empty()) {
        if (item->type == ItemType::Weapon) hint = "左鍵 / ENTER：裝備";
        else if (item->type == ItemType::Pill) hint = "左鍵 / ENTER：放進丹藥欄";
    }
    shadowText(zh, colText(), x, y + LINE, 0, describe(*item));
    if (!hint.empty())
        shadowText(zh, colGold(), infoBox.x + infoBox.w - 12, y + LINE, ALLEGRO_ALIGN_RIGHT, hint);
}

void InventoryPanel::draw(const Player& player, const ALLEGRO_FONT* font, const ALLEGRO_FONT* zhFont,
                          ALLEGRO_BITMAP* portrait) {
    if (!opened) return;
    const ALLEGRO_FONT* zh = pick(zhFont, font);
    const Inventory& inv = player.getInventory();

    // ---- 1. 後面的遊戲畫面變暗 ----
    al_draw_filled_rectangle(0, 0, screenW, screenH, colDim());

    // ---- 2. 面板本體：深棕底 + 黑外框 + 青綠內框 + 四角金色小方塊 ----
    float x1 = panel.x, y1 = panel.y, x2 = panel.x + panel.w, y2 = panel.y + panel.h;
    al_draw_filled_rectangle(x1, y1, x2, y2, colPanel());
    al_draw_rectangle(x1, y1, x2, y2, colOuter(), 6);
    al_draw_rectangle(x1 + 6, y1 + 6, x2 - 6, y2 - 6, colTeal(), 2);
    const float C = 8;
    float cx[2] = { x1 + 2, x2 - 2 - C }, cy[2] = { y1 + 2, y2 - 2 - C };
    for (float px : cx) for (float py : cy) al_draw_filled_rectangle(px, py, px + C, py + C, colGold());

    // ---- 3. 左上：主角立繪 ----
    const Box& pb = portraitBox;
    al_draw_filled_rectangle(pb.x, pb.y, pb.x + pb.w, pb.y + pb.h, colInner());
    al_draw_rectangle(pb.x, pb.y, pb.x + pb.w, pb.y + pb.h, colTeal(), 2);
    if (portraitImg) {
        // 大圖已經是 192×192，原尺寸畫（不縮放，像素才清楚）；人物在圖的正中間、腳貼圖的底部
        float w = al_get_bitmap_width(portraitImg), h = al_get_bitmap_height(portraitImg);
        al_draw_bitmap(portraitImg, (int)(pb.x + (pb.w - w) / 2), (int)(pb.y + pb.h - h - 4), 0);
    } else if (portrait) {
        float w = al_get_bitmap_width(portrait) * PORTRAIT_SCALE;
        float h = al_get_bitmap_height(portrait) * PORTRAIT_SCALE;
        // 腳底貼齊框的底部、左右置中
        al_draw_scaled_bitmap(portrait, 0, 0, al_get_bitmap_width(portrait), al_get_bitmap_height(portrait),
                              pb.x + (pb.w - w) / 2, pb.y + pb.h - h - 4, w, h, 0);
    }

    // ---- 4. 裝備欄：武器、丹藥 ----
    bool hw = hoverSpot == Spot::Weapon, hp = hoverSpot == Spot::Pill;
    const ItemStack& pill = player.getPillSlot();
    drawSlot(weaponBox, player.getWeapon(), 1, hw, font);
    drawSlot(pillBox, pill.itemId, pill.count, hp, font);

    float labelX = weaponBox.x + SLOT + 10;
    shadowText(zh, colGold(), labelX, weaponBox.y + 4, 0, "武器");
    const ItemInfo* weapon = ItemDB::find(player.getWeapon());
    std::string weaponText = weapon ? weapon->name : (player.getWeapon().empty() ? "（空手）" : player.getWeapon());
    shadowText(zh, colText(), labelX, weaponBox.y + 4 + LINE, 0, weaponText);

    shadowText(zh, colGold(), labelX, pillBox.y + 4, 0, "丹藥 [X]");
    std::string pillText = "（空）";
    if (pill.count > 0) {
        const ItemInfo* info = ItemDB::find(pill.itemId);
        pillText = std::string(info ? info->name : pill.itemId.c_str()) + " x" + std::to_string(pill.count);
    }
    shadowText(zh, colText(), labelX, pillBox.y + 4 + LINE, 0, pillText);

    // ---- 5. 右上：角色數值 ----
    float sx = labelX + 150, sy = portraitBox.y + 4;
    char buf[64];
    shadowText(zh, colGold(), sx, sy, 0, std::string("境界　") + player.realmName());
    if (player.reachedFoundation()) std::snprintf(buf, sizeof(buf), "修為　圓滿");
    else std::snprintf(buf, sizeof(buf), "修為　%d / %d", player.getCultivation(), player.cultivationNeeded());
    shadowText(zh, colText(), sx, sy + LINE, 0, buf);
    std::snprintf(buf, sizeof(buf), "生命　%d / %d", player.getHp(), player.getMaxHp());
    shadowText(zh, colText(), sx, sy + LINE * 2, 0, buf);
    std::snprintf(buf, sizeof(buf), "攻擊　%d", player.attackPower());
    shadowText(zh, colText(), sx, sy + LINE * 3, 0, buf);
    std::snprintf(buf, sizeof(buf), "防禦　%d", player.getDef());
    shadowText(zh, colText(), sx, sy + LINE * 4, 0, buf);
    if (player.foundationPillActive())
        shadowText(zh, al_map_rgb(150, 230, 170), sx, sy + LINE * 5, 0, "築基丹藥力生效中");

    // ---- 6. 背包格子 9×3 ----
    shadowText(zh, colGold(), gridArea.x, gridArea.y - 30, 0, "背包");
    for (int i = 0; i < COLS * ROWS; i++) {
        std::string id = inv.idAt(i);   // 超過物品數量會拿到 ""，就是空格
        Box b = gridSlot(i);
        drawSlot(b, id, id.empty() ? 0 : inv.count(id), false, font);
    }
    // 鍵盤選擇框（金色）
    Box sel = gridSlot(selected);
    al_draw_rectangle(sel.x + 2, sel.y + 2, sel.x + sel.w - 2, sel.y + sel.h - 2, colGold(), 3);

    // 物品種類超過格子數（目前不會發生，ItemDB 才 17 種）
    if (inv.size() > COLS * ROWS) {
        std::snprintf(buf, sizeof(buf), "還有 %d 種放不下", inv.size() - COLS * ROWS);
        shadowText(zh, al_map_rgb(255, 120, 120), gridArea.x + gridArea.w, gridArea.y - 30, ALLEGRO_ALIGN_RIGHT, buf);
    }

    // ---- 7. 說明區 + 最下面的操作提示 ----
    drawInfo(player, font, zhFont);
    shadowText(zh, colGray(), panel.x + panel.w / 2, infoBox.y + infoBox.h + 6, ALLEGRO_ALIGN_CENTRE,
               "[I] 關閉　左鍵 / ENTER：使用　[X] 吃丹藥");
}
