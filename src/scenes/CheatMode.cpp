#include "CheatMode.h"
#include "Text.h"
#include "UiText.h"
#include <allegro5/allegro_primitives.h>
#include <string>

void CheatMode::draw(const ALLEGRO_FONT* font, int screenW, int screenH) const {
    if (!on || !font) return;

    // 面板用 22px 中文字型（Demo 時投影比較看得清楚），沒有就用傳進來的字型
    const ALLEGRO_FONT* f = zhFontFor(2);
    if (!f) f = font;

    const int lineCount = sizeof(TXT_CHEAT_LINES) / sizeof(TXT_CHEAT_LINES[0]);   // 9 行
    float lineH = al_get_font_line_height(f) + 4;
    float panelW = 270;
    float panelH = lineH * (lineCount + 1) + 12;   // +1 = 標題那一行

    // 右下角，留出最下面「地圖名稱」那一行的空間
    float x = screenW - panelW - 10;
    // （地圖名稱用 11px 字，大約 11 + 10 像素高，再多留一點空隙）
    float y = screenH - panelH - 36;

    // 半透明黑底 + 紅框，一眼就看得出現在是作弊模式
    al_draw_filled_rectangle(x, y, x + panelW, y + panelH, al_map_rgba(0, 0, 0, 170));
    al_draw_rectangle(x, y, x + panelW, y + panelH, al_map_rgb(230, 70, 70), 2);

    float tx = x + 10, ty = y + 6;
    al_draw_text(f, al_map_rgb(255, 110, 110), tx, ty, 0, TXT_CHEAT_TITLE);
    ty += lineH;

    for (int i = 0; i < lineCount; i++) {
        std::string line = TXT_CHEAT_LINES[i];
        ALLEGRO_COLOR color = al_map_rgb(230, 230, 230);

        // 第 4 行（無敵）和第 5 行（兩倍速）是開關：後面接「開 / 關」，開著時字變綠色
        bool isToggle = (i == 3 || i == 4);
        if (isToggle) {
            bool state = (i == 3) ? god : fast;
            line += "：";
            line += state ? TXT_CHEAT_STATE_ON : TXT_CHEAT_STATE_OFF;
            if (state) color = al_map_rgb(120, 255, 140);
        }
        al_draw_text(f, color, tx, ty, 0, line.c_str());
        ty += lineH;
    }
}
