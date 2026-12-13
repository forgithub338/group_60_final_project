#ifndef BUTTON_H
#define BUTTON_H
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <string>

class Button {
public:
    Button(const std::string& label, float cx, float cy, float w = 240, float h = 96);

    bool contains(float mx, float my) const;

    void draw(const ALLEGRO_FONT* font, ALLEGRO_BITMAP* normalImg, ALLEGRO_BITMAP* hoverImg,
              bool highlighted) const;

private:
    std::string label;
    float x, y, w, h;
};

#endif