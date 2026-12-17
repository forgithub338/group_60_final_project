#include "NPC.h"
#include "Text.h"
#include <allegro5/allegro_primitives.h>

namespace {
    constexpr float NPC_SIZE = 32;     // 碰撞框 = 腳底 32×32
    constexpr float DRAW_SIZE = 32 * SPRITE_SCALE;   // 圖畫出來的大小（原本 32，放大兩倍 = 64）
    constexpr float TALK_RANGE = 32;   // 圖變大了，可以對話的距離也放寬一點（24 -> 32）

    const char* NAMES[] = { TXT_NPC_ELDER, TXT_NPC_SMITH, TXT_NPC_HERBALIST };
}

NPC::NPC(NpcId id, float x, float y) : Entity(x, y, NPC_SIZE, NPC_SIZE), id(id) {
    const ALLEGRO_COLOR colors[] = { al_map_rgb(230, 230, 230), al_map_rgb(230, 140, 60), al_map_rgb(90, 200, 120) };
    setColor(colors[(int)id]);
}

bool NPC::inTalkRange(const Rect& who) const {
    Rect range = { x - TALK_RANGE, y - TALK_RANGE, w + TALK_RANGE*2, h + TALK_RANGE*2 };
    return range.intersects(who);
}

float NPC::visualTop() const {
    return y + h - DRAW_SIZE;   // 圖的底部 = 碰撞框底部，所以圖頂 = 底部往上 DRAW_SIZE
}

void NPC::draw(float camX, float camY) const {
    // 圖的「底部中央」對齊碰撞框的底部中央
    float dx = x - camX + w / 2 - DRAW_SIZE / 2;
    float dy = visualTop() - camY;
    if (sprite) {
        al_draw_scaled_bitmap(sprite, 0, 0, al_get_bitmap_width(sprite), al_get_bitmap_height(sprite),
                              dx, dy, DRAW_SIZE, DRAW_SIZE, 0);
    } else {
        al_draw_filled_rectangle(dx, dy, dx + DRAW_SIZE, dy + DRAW_SIZE, color);
    }
}

const char* NPC::getName() const {
    return NAMES[(int)id];
}
