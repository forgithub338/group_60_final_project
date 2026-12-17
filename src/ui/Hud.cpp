#include "Hud.h"
#include "Text.h"
#include "UiText.h"
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

namespace {
    // ---- 位置 / 尺寸（想搬 HUD 改這裡就好）----
    constexpr float PANEL_X = 12, PANEL_Y = 12;   // hud_panel 左上角
    constexpr float PANEL_W = 360, PANEL_H = 140; // hud_panel.png 原尺寸，不縮放才不會糊

    // 面板裡每一列的位置（相對 PANEL_X / PANEL_Y）
    constexpr float REALM_Y = 24;                 // 第一列：境界文字（往上提，跟下面的條拉開距離）
    constexpr float TEXT_PAD = 36;                // 第一列文字離面板左右邊多遠（避開四個角的金色雲紋）
    constexpr float ICON_X = 20;                  // 第二、三列：左邊的小圖示
    constexpr float BAR_X = 58;                   // 條的外框左上角
    constexpr float HP_Y = 56;                    // 生命條外框的 y
    constexpr float QI_Y = 84;                    // 修為條外框的 y

    // 條的外框 240×24，裡面的填色圖 209×14 要畫在外框的 (13, 5)
    constexpr float FRAME_W = 240, FRAME_H = 24;
    constexpr float FILL_X = 13, FILL_Y = 5, FILL_W = 209, FILL_H = 14;

    // 面板下面那一排：武器格、丹藥格、攻擊 / 防禦
    constexpr float SLOT = 60;                    // slot.png 40×40 放大 1.5 倍，跟背包一樣大
    constexpr float ROW_Y = PANEL_Y + PANEL_H + 6;
    constexpr float STATS_X = PANEL_X + SLOT * 2 + 16;   // 數值框從第二格右邊開始
    constexpr float STATS_W = PANEL_X + PANEL_W - STATS_X;

    // ---- 顏色：跟 InventoryPanel 同一組木頭棕 + 青綠 ----
    ALLEGRO_COLOR colGold()  { return al_map_rgb(232, 190, 90); }
    ALLEGRO_COLOR colText()  { return al_map_rgb(240, 232, 214); }
    ALLEGRO_COLOR colTeal()  { return al_map_rgb(78, 150, 128); }
    ALLEGRO_COLOR colGreen() { return al_map_rgb(150, 235, 160); }
    ALLEGRO_COLOR colInner() { return al_map_rgba(20, 13, 10, 190); }   // 黑色系半透明不用管預乘 alpha
    ALLEGRO_COLOR colEdge()  { return al_map_rgb(22, 14, 10); }

    const ALLEGRO_FONT* pick(const ALLEGRO_FONT* zh, const ALLEGRO_FONT* fallback) {
        return zh ? zh : fallback;
    }

    // 有陰影的文字（HUD 疊在草地上，沒陰影會看不清楚）
    void shadowText(const ALLEGRO_FONT* f, ALLEGRO_COLOR c, float x, float y, int flags, const std::string& s) {
        al_draw_text(f, al_map_rgba(0, 0, 0, 200), x + 2, y + 2, flags, s.c_str());
        al_draw_text(f, c, x, y, flags, s.c_str());
    }

    // 讓文字的「中線」對齊 centerY：字型高度不一樣也能置中
    float textTopFor(const ALLEGRO_FONT* f, float centerY) {
        return std::floor(centerY - al_get_font_line_height(f) / 2.0f);
    }

    ALLEGRO_BITMAP* load(const char* name) {
        std::string path = std::string("assets/images/uiComponent/") + name;
        ALLEGRO_BITMAP* bmp = al_load_bitmap(path.c_str());
        if (!bmp) std::fprintf(stderr, "Hud: can't load %s, using plain shapes\n", path.c_str());
        return bmp;
    }

    // 32×32 小圖示：有圖畫圖，沒圖畫一個色點頂替
    void drawIcon(ALLEGRO_BITMAP* bmp, float x, float y, ALLEGRO_COLOR fallback) {
        if (bmp) al_draw_bitmap(bmp, x, y, 0);
        else al_draw_filled_circle(x + 16, y + 16, 10, fallback);
    }
}

Hud::Hud() {
    panelImg       = load("hud_panel_360x140.png");
    barFrameImg    = load("hud_bar_frame.png");
    barHpImg       = load("hud_bar_hp.png");
    barQiImg       = load("hud_bar_qi.png");
    iconHpImg      = load("icon_hp.png");
    iconQiImg      = load("icon_qi.png");
    iconAtkImg     = load("icon_atk.png");
    iconDefImg     = load("icon_def.png");
    slotImg        = load("slot.png");
    ghostWeaponImg = load("slot_ghost_weapon.png");
    ghostPillImg   = load("slot_ghost_pill.png");
}

Hud::~Hud() {
    ALLEGRO_BITMAP* all[] = { panelImg, iconQiImg, barFrameImg, barHpImg, barQiImg, iconHpImg, iconAtkImg,
                              iconDefImg, slotImg, ghostWeaponImg, ghostPillImg };
    for (ALLEGRO_BITMAP* bmp : all) if (bmp) al_destroy_bitmap(bmp);
    for (auto& [id, bmp] : icons) if (bmp) al_destroy_bitmap(bmp);
}

float Hud::bottom() { return ROW_Y + SLOT; }

ALLEGRO_BITMAP* Hud::icon(const std::string& itemId) const {
    auto it = icons.find(itemId);
    if (it != icons.end()) return it->second;

    // 圖示檔名 = 物品 id，例如 heal_pill -> assets/images/item/heal_pill.png（跟背包同一套）
    ALLEGRO_BITMAP* bmp = al_load_bitmap(("assets/images/item/" + itemId + ".png").c_str());
    if (!bmp) std::fprintf(stderr, "Hud: no icon for %s\n", itemId.c_str());
    icons[itemId] = bmp;
    return bmp;
}

void Hud::drawBar(float x, float y, ALLEGRO_BITMAP* fill, ALLEGRO_COLOR fallback, float ratio,
                  const std::string& text, const ALLEGRO_FONT* f) const {
    ratio = std::clamp(ratio, 0.0f, 1.0f);

    // 1. 外框（中間是深色凹槽）
    if (barFrameImg) {
        al_draw_bitmap(barFrameImg, x, y, 0);
    } else {
        al_draw_filled_rectangle(x, y, x + FRAME_W, y + FRAME_H, colEdge());
    }

    // 2. 填色：只「裁切」填色圖的左邊一段來畫，不是把整張圖壓扁
    //    al_draw_bitmap_region(圖, 來源x, 來源y, 來源寬, 來源高, 畫到x, 畫到y, flags)
    float w = std::floor(FILL_W * ratio);
    if (w > 0) {
        if (fill) al_draw_bitmap_region(fill, 0, 0, w, FILL_H, x + FILL_X, y + FILL_Y, 0);
        else al_draw_filled_rectangle(x + FILL_X, y + FILL_Y, x + FILL_X + w, y + FILL_Y + FILL_H, fallback);
    }

    // 3. 數字疊在條的正中間
    shadowText(f, colText(), x + FRAME_W / 2, textTopFor(f, y + FRAME_H / 2), ALLEGRO_ALIGN_CENTRE, text);
}

void Hud::drawSlot(float x, float y, const std::string& itemId, int count, ALLEGRO_BITMAP* ghost,
                   const char* key, const ALLEGRO_FONT* font) const {
    // 1. 格子底圖（跟背包一樣：slot.png 放大到 60×60）
    if (slotImg) {
        al_draw_scaled_bitmap(slotImg, 0, 0, al_get_bitmap_width(slotImg), al_get_bitmap_height(slotImg),
                              x, y, SLOT, SLOT, 0);
    } else {
        al_draw_filled_rectangle(x, y, x + SLOT, y + SLOT, colInner());
        al_draw_rectangle(x + 1, y + 1, x + SLOT - 1, y + SLOT - 1, colTeal(), 2);
    }

    // 2. 物品圖示 32×32 原尺寸置中；空格就畫半透明剪影（圖本身已經是半透明，直接畫）
    ALLEGRO_BITMAP* bmp = itemId.empty() ? ghost : icon(itemId);
    if (bmp) {
        float iw = al_get_bitmap_width(bmp), ih = al_get_bitmap_height(bmp);
        al_draw_bitmap(bmp, (int)(x + (SLOT - iw) / 2), (int)(y + (SLOT - ih) / 2), 0);
    } else if (!itemId.empty()) {
        al_draw_filled_rectangle(x + 18, y + 18, x + SLOT - 18, y + SLOT - 18, al_map_rgb(150, 110, 80));
    }

    // 3. 左上角：按鍵提示（像 Minecraft 快捷欄的數字），內建 8px 字型放大 2 倍
    drawTextScaled(font, colGold(), x + 6, y + 5, 2, 0, key);

    // 4. 右下角：數量，超過 1 個才顯示（內建字型放大 2 倍）
    if (count > 1) {
        std::string n = std::to_string(count);
        drawTextScaled(font, colText(), x + SLOT - 6, y + SLOT - 22, 2, ALLEGRO_ALIGN_RIGHT, n.c_str());
    }
}

void Hud::draw(const Player& player, const ALLEGRO_FONT* font, const ALLEGRO_FONT* zhFont) const {
    const ALLEGRO_FONT* zh = pick(zhFont, font);
    const float px = PANEL_X, py = PANEL_Y;

    // ===== 1. 木頭面板底圖 =====
    if (panelImg) {
        al_draw_bitmap(panelImg, px, py, 0);
    } else {
        al_draw_filled_rectangle(px, py, px + PANEL_W, py + PANEL_H, al_map_rgba(46, 32, 24, 230));
        al_draw_rectangle(px + 1, py + 1, px + PANEL_W - 1, py + PANEL_H - 1, colTeal(), 2);
    }

    // ===== 2. 第一列：境界（左）+ 狀態提示（右）=====
    shadowText(zh, colGold(), px + TEXT_PAD, py + REALM_Y, 0, player.realmName());

    // 右邊的小提示，一次只顯示最重要的一個
    double t = al_get_time();
    if (player.reachedFoundation()) {
        shadowText(zh, colGold(), px + PANEL_W - TEXT_PAD, py + REALM_Y, ALLEGRO_ALIGN_RIGHT, TXT_HUD_MAXED);
    } else if (player.canBreakthrough()) {
        // 修為滿了：閃爍提醒按 K（sin 讓亮度在 0.55~1 之間來回）
        float k = 0.775f + 0.225f * std::sin(t * 6.0);
        ALLEGRO_COLOR c = al_map_rgb_f(0.59f * k, 0.92f * k, 0.63f * k);
        shadowText(zh, c, px + PANEL_W - TEXT_PAD, py + REALM_Y, ALLEGRO_ALIGN_RIGHT, TXT_HUD_CAN_BREAK);
    } else if (player.foundationPillActive()) {
        shadowText(zh, colGreen(), px + PANEL_W - TEXT_PAD, py + REALM_Y, ALLEGRO_ALIGN_RIGHT, TXT_HUD_PILL_ACTIVE);
    }

    // ===== 3. 生命條 =====
    drawIcon(iconHpImg, px + ICON_X, py + HP_Y + FRAME_H / 2 - 16, al_map_rgb(220, 50, 50));
    float hpRatio = player.getMaxHp() > 0 ? (float)player.getHp() / player.getMaxHp() : 0;
    std::string hpText = textf(TXT_FMT_HUD_VALUE, player.getHp(), player.getMaxHp());
    drawBar(px + BAR_X, py + HP_Y, barHpImg, al_map_rgb(200, 40, 40), hpRatio, hpText, zh);

    // ===== 4. 修為條（icon_qi.png 靈氣火焰；圖載入失敗才退回寫一個「修」字）=====
    if (iconQiImg) al_draw_bitmap(iconQiImg, px + ICON_X, py + QI_Y + FRAME_H / 2 - 16, 0);
    else shadowText(zh, colTeal(), px + ICON_X + 16, textTopFor(zh, py + QI_Y + FRAME_H / 2), ALLEGRO_ALIGN_CENTRE, TXT_HUD_QI_GLYPH);
    float qiRatio;
    std::string qiText;
    if (player.reachedFoundation()) {
        qiRatio = 1.0f;
        qiText = TXT_HUD_QI_FULL;
    } else {
        int need = player.cultivationNeeded();
        qiRatio = need > 0 ? (float)player.getCultivation() / need : 0;
        qiText = textf(TXT_FMT_HUD_VALUE, player.getCultivation(), need);
    }
    drawBar(px + BAR_X, py + QI_Y, barQiImg, al_map_rgb(40, 170, 140), qiRatio, qiText, zh);

    // ===== 5. 面板下面：武器格 + 丹藥格（跟背包同一種格子）=====
    drawSlot(px, ROW_Y, player.getWeapon(), 1, ghostWeaponImg, TXT_HUD_KEY_WEAPON, font);
    const ItemStack& pill = player.getPillSlot();
    drawSlot(px + SLOT + 4, ROW_Y, pill.count > 0 ? pill.itemId : "", pill.count, ghostPillImg, TXT_HUD_KEY_PILL, font);

    // ===== 6. 攻擊 / 防禦：深色底框 + 圖示 + 數字 =====
    float sx = STATS_X, sy = ROW_Y + 6, sh = SLOT - 12;
    al_draw_filled_rounded_rectangle(sx, sy, sx + STATS_W, sy + sh, 6, 6, colInner());
    al_draw_rounded_rectangle(sx + 1, sy + 1, sx + STATS_W - 1, sy + sh - 1, 6, 6, colTeal(), 2);

    float iconY = sy + (sh - 32) / 2;
    float textY = textTopFor(zh, sy + sh / 2);
    float half = STATS_W / 2;

    drawIcon(iconAtkImg, sx + 12, iconY, al_map_rgb(220, 220, 230));
    shadowText(zh, colText(), sx + 50, textY, 0, std::to_string(player.attackPower()));

    drawIcon(iconDefImg, sx + half + 8, iconY, al_map_rgb(78, 150, 128));
    shadowText(zh, colText(), sx + half + 46, textY, 0, std::to_string(player.getDef()));
}
