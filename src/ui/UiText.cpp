#include "UiText.h"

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
    if (shadow) {
        drawOnce(font, al_map_rgba(0, 0, 0, 200), x + scale, y + scale, scale, flags, text);
    }
    drawOnce(font, color, x, y, scale, flags, text);
}