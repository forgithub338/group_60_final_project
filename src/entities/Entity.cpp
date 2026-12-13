#include "Entity.h"
#include <allegro5/allegro_primitives.h>

bool Rect::intersects(const Rect& o) const {
    return x < o.x + o.w && x + w > o.x &&
           y < o.y + o.h && y + h > o.y;
}

Entity::Entity(float x, float y, float w, float h) : x(x), y(y), w(w), h(h) {}

void Entity::draw(float camX, float camY) const {
    float sx = x - camX;
    float sy = y - camY;

    if (sprite) {
        al_draw_scaled_bitmap(sprite, 0, 0, al_get_bitmap_width(sprite), al_get_bitmap_height(sprite), sx, sy, w, h, 0);
    } else {
        al_draw_filled_rectangle(sx, sy, sx+w, sy+h, color);
    }
}