#include "UiText.h"
#include <allegro5/allegro_ttf.h>
#include <cstdio>

namespace {
    const char* ZH_FONT_PATH = "assets/fonts/Cubic_11.ttf";
    const int ZH_SIZES[] = { 11, 22, 33, 44, 55 };   // Cubic 11 最清楚的幾個大小
    const int ZH_COUNT = 5;

    ALLEGRO_FONT* zhFonts[ZH_COUNT] = {};   // 載入過的字型（nullptr = 還沒載或載入失敗）
    bool zhTried[ZH_COUNT] = {};            // 試過了沒（失敗的話不要每一幀都重試）

    // 內建字型放大 scale 倍 = 8 × scale 像素高，挑一個最接近的 Cubic 大小
    int sizeIndexFor(float scale) {
        float px = 8 * scale;
        if (px <= 10) return 0;   // 11（原本沒放大的 8px 字）
        if (px <= 20) return 1;   // 22
        if (px <= 28) return 2;   // 33
        if (px <= 40) return 3;   // 44
        return 4;                 // 55
    }
}

const ALLEGRO_FONT* zhFontFor(float scale) {
    int i = sizeIndexFor(scale);
    if (!zhTried[i]) {
        zhTried[i] = true;
        // MONOCHROME：不要反鋸齒，像素字才不會糊掉
        zhFonts[i] = al_load_ttf_font(ZH_FONT_PATH, ZH_SIZES[i], ALLEGRO_TTF_MONOCHROME);
        if (!zhFonts[i]) std::fprintf(stderr, "UiText: can't load %s (size %d), using builtin font\n", ZH_FONT_PATH, ZH_SIZES[i]);
    }
    return zhFonts[i];
}

void destroyZhFonts() {
    for (int i = 0; i < ZH_COUNT; i++) {
        if (zhFonts[i]) al_destroy_font(zhFonts[i]);
        zhFonts[i] = nullptr;
        zhTried[i] = false;
    }
}

static void drawOnce(const ALLEGRO_FONT* font, ALLEGRO_COLOR color, float x, float y,
                     float scale, int flags, const char* text) {
    // 「變換」(transform) 就像一個濾鏡：之後畫的所有東西都會先被縮放、再被平移。
    // 我們把文字畫在 (0,0)，讓變換把它放大 scale 倍並搬到 (x, y)。
    ALLEGRO_TRANSFORM old = *al_get_current_transform();  // 先記住原本的，畫完要還原
    ALLEGRO_TRANSFORM t;
    al_identity_transform(&t);             // 從「什麼都不做」開始
    al_scale_transform(&t, scale, scale);  // 先放大
    al_translate_transform(&t, x, y);      // 再移到 (x, y)
    al_compose_transform(&t, &old);        // 疊上原本的變換（目前是單位變換，保險起見）
    al_use_transform(&t);

    al_draw_text(font, color, 0, 0, flags, text);

    al_use_transform(&old);                // 一定要還原，不然後面畫的東西全部會被放大
}

void drawTextScaled(const ALLEGRO_FONT* font, ALLEGRO_COLOR color, float x, float y,
                    float scale, int flags, const char* text, bool shadow) {
    // 1. 有中文字型：直接用對應大小的字型畫，不用放大
    if (const ALLEGRO_FONT* zh = zhFontFor(scale)) {
        // 原本內建字型的字高 = 8 × scale；中文字型的行高不一樣，往上 / 往下挪一點讓它置中
        float ty = y + (8 * scale - al_get_font_line_height(zh)) / 2;
        float off = scale < 2 ? 1 : scale;   // 影子偏移，跟原本差不多
        if (shadow) al_draw_text(zh, al_map_rgba(0, 0, 0, 200), x + off, ty + off, flags, text);
        al_draw_text(zh, color, x, ty, flags, text);
        return;
    }

    // 2. 沒有中文字型：退回內建 8px 英文字型放大
    if (shadow) {
        drawOnce(font, al_map_rgba(0, 0, 0, 200), x + scale, y + scale, scale, flags, text);
    }
    drawOnce(font, color, x, y, scale, flags, text);
}
