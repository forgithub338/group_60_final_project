#include "Button.h"
#include "UiText.h"
#include <allegro5/allegro_primitives.h>

Button::Button(const std::string& label, float cx, float cy, float w, float h) 
    : label(label), x(cx - w/2), y(cy - h/2), w(w), h(h) {}

bool Button::contains(float mx, float my) const {
    return mx >= x && mx <= x+w && my >= y && my <= y+h;
}

void Button::draw(const ALLEGRO_FONT* font, ALLEGRO_BITMAP* normalImg, ALLEGRO_BITMAP* hoverImg,
                  bool highlighted) const {
    ALLEGRO_BITMAP* img = highlighted ? hoverImg : normalImg;
    if (img) {
        al_draw_scaled_bitmap(img, 0, 0, al_get_bitmap_width(img), al_get_bitmap_height(img), x, y, w, h, 0);
    } else {
        ALLEGRO_COLOR fill = highlighted ? al_map_rgb(150, 110, 50) : al_map_rgb(80, 55, 35);
        al_draw_filled_rounded_rectangle(x, y, x+w, y+h, 10, 10, fill);
    }

    ALLEGRO_COLOR color = highlighted ? al_map_rgb(255, 215, 90) : al_map_rgb(240, 230, 210);
    drawTextScaled(font, color, x + w/2, y + h/2 - 12, 3, ALLEGRO_ALIGN_CENTRE, label.c_str());
}