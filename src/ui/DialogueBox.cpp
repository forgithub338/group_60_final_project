#include "DialogueBox.h"
#include "Text.h"
#include <allegro5/allegro_primitives.h>
#include <cmath>

namespace {
    constexpr float CHARS_PER_SEC = 30; // 打字速度：每秒幾個字

    int utf8Length(const std::string& s) {
        int n = 0;
        for (unsigned char b : s) if ((b & 0xC0) != 0x80) n++;
        return n;
    }

    // 前 n 個字共佔幾個位元組（用來 substr 出「前 n 個字」）
    size_t utf8Bytes(const std::string& s, int n) {
        size_t i = 0;
        while (i < s.size() && n > 0) {
            i++;                                                         // 這個字的第一個位元組
            while (i < s.size() && ((unsigned char)s[i] & 0xC0) == 0x80) i++;   // 跳過後續位元組
            n--;
        }
        return i;
    }
}

void DialogueBox::open(const std::string& speaker, ALLEGRO_BITMAP* portrait, const std::vector<std::string>& lines) {
    if (lines.empty()) return;
    this->speaker = speaker;
    this->portrait = portrait;
    this->lines = lines;
    lineIndex = 0;
    shownChars = 0;
    open_ = true;
}

bool DialogueBox::next() {
    if (!open_) return false;
    int total = utf8Length(lines[lineIndex]);
    if (shownChars < total) {
        shownChars = (float)total;
        return false;
    }
    if (lineIndex + 1 < (int)lines.size()) {   // 還有下一句
        lineIndex++;
        shownChars = 0;
        return false;
    }
    open_ = false;                     // 最後一句也看完了
    return true;
}

void DialogueBox::update(double dt) {
    if (!open_) return;
    shownChars += CHARS_PER_SEC * dt;
    int total = utf8Length(lines[lineIndex]);
    if (shownChars > total) shownChars = (float)total;
    blinkTimer += dt;
}

std::vector<std::string> DialogueBox::wrap(const std::string& text, float maxWidth) const {
    std::vector<std::string> out;
    std::string cur;
    size_t i = 0;
    while (i < text.size()) {
        size_t len = utf8Bytes(text.substr(i), 1);   // 下一個字佔幾個位元組
        std::string ch = text.substr(i, len);
        if (!cur.empty() && al_get_text_width(font, (cur + ch).c_str()) > maxWidth) {
            out.push_back(cur);                      // 放不下了：換行
            cur.clear();
        }
        cur += ch;
        i += len;
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
}

void DialogueBox::draw(int screenW, int screenH) const {
    if (!open_) return;

    // 對話框的位置：畫面下方，左右留 40 像素
    const float boxH = 170;
    const float x = 40, y = screenH - boxH - 20, w = screenW - 80, h = boxH;

    // 半透明深色底 + 金色外框
    al_draw_filled_rounded_rectangle(x, y, x + w, y + h, 10, 10, al_map_rgba(15, 20, 35, 225));
    al_draw_rounded_rectangle(x, y, x + w, y + h, 10, 10, al_map_rgb(220, 180, 90), 3);

    // 左邊頭像（128x128）。沒有圖就畫一個灰框
    float px = x + 20, py = y + (h - 128) / 2;
    if (portrait) {
        al_draw_scaled_bitmap(portrait, 0, 0, al_get_bitmap_width(portrait), al_get_bitmap_height(portrait),
                              px, py, 128, 128, 0);
    } else {
        al_draw_rectangle(px, py, px + 128, py + 128, al_map_rgb(120, 120, 120), 2);
    }

    // 名字（金色）
    float tx = px + 128 + 24;
    al_draw_text(font, al_map_rgb(255, 215, 100), tx, y + 18, 0, speaker.c_str());

    // 這一句：只取前 shownChars 個字，再自動換行
    const std::string& line = lines[lineIndex];
    std::string visible = line.substr(0, utf8Bytes(line, (int)shownChars));
    float lineH = al_get_font_line_height(font) + 8;
    float ty = y + 18 + lineH + 6;
    for (const std::string& row : wrap(visible, x + w - 30 - tx)) {
        al_draw_text(font, al_map_rgb(240, 240, 240), tx, ty, 0, row.c_str());
        ty += lineH;
    }

    // 整句顯示完：右下角閃一個「▼」提示按 E（用三角形畫，不靠字型）
    if (shownChars >= utf8Length(line) && std::fmod(blinkTimer, 0.8) < 0.5) {
        float ax = x + w - 34, ay = y + h - 30;
        al_draw_filled_triangle(ax, ay, ax + 16, ay, ax + 8, ay + 10, al_map_rgb(255, 215, 100));
        al_draw_text(font, al_map_rgb(200, 200, 200), ax - 8, ay - 6, ALLEGRO_ALIGN_RIGHT, TXT_DIALOGUE_NEXT_KEY);
    }
}