#include "EndScene.h"
#include "UiText.h"
#include "AudioManager.h"
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <algorithm>
#include <cstdio>

// Cubic 11 是「11 像素」的像素字型，大小用 11 的倍數畫出來最清楚、不會糊
static const int FONT_SIZES[3] = { 22, 33, 55 };
static const float BUILTIN_SCALE[3] = { 2, 3, 5 };   // 退回內建字型（8px）時的放大倍數

EndScene::EndScene(const ALLEGRO_FONT* font, const char* backgroundPath, ALLEGRO_COLOR fadeFrom) : font(font), fadeFrom(fadeFrom) {
    background = al_load_bitmap(backgroundPath);
    buttonImg = al_load_bitmap("assets/images/uiComponent/button.png");
    buttonHoverImg = al_load_bitmap("assets/images/uiComponent/button_hover.png");
    if (!background) std::fprintf(stderr, "EndScene: can't load %s\n", backgroundPath);

    // ALLEGRO_TTF_MONOCHROME：不做反鋸齒，像素字型才會是銳利的方塊
    for (int i=0;i<3;i++) 
        ttf[i] = al_load_ttf_font("assets/fonts/Cubic_11.ttf", FONT_SIZES[i], ALLEGRO_TTF_MONOCHROME);
    if (!ttf[0]) std::fprintf(stderr, "EndScene: no Chinese font, using English text\n");
}

EndScene::~EndScene() {
    al_destroy_bitmap(background);
    al_destroy_bitmap(buttonImg);
    al_destroy_bitmap(buttonHoverImg);
    for (ALLEGRO_FONT* f : ttf) if (f) al_destroy_font(f);
}

void EndScene::handleEvent(const ALLEGRO_EVENT& ev) {
    if (time < INPUT_DELAY) return;
    int count = (int)buttons.size();
    
    if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
        switch (ev.keyboard.keycode) {
            case ALLEGRO_KEY_UP:
            case ALLEGRO_KEY_W:
            case ALLEGRO_KEY_LEFT:
            case ALLEGRO_KEY_A:
                selected = selected < 0 ? count - 1 : (selected - 1 + count) % count;
                AudioManager::play("ui_click");
                break;
            case ALLEGRO_KEY_DOWN:
            case ALLEGRO_KEY_S:
            case ALLEGRO_KEY_RIGHT:
            case ALLEGRO_KEY_D:
                selected = selected < 0 ? 0 : (selected + 1) % count;
                AudioManager::play("ui_click");
                break;
            case ALLEGRO_KEY_ENTER:
            case ALLEGRO_KEY_SPACE:
                if (selected < 0) break;
                AudioManager::play("ui_confirm");   
                activate(selected);
                break;
        }
    } else if (ev.type == ALLEGRO_EVENT_MOUSE_AXES) {
        for (int i = 0; i < count; ++i) {
            if (buttons[i].contains(ev.mouse.x, ev.mouse.y) && selected != i) {
                selected = i;
                AudioManager::play("ui_click");
            }
        }
    } else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && ev.mouse.button == 1) {
        for (int i = 0; i < count; ++i) {
            if (buttons[i].contains(ev.mouse.x, ev.mouse.y)) {
                AudioManager::play("ui_confirm");   
                activate(i);
            }
        }
    }
}

void EndScene::update(double dt) {
    time += dt;
}

void EndScene::draw() {
    if (background) al_draw_bitmap(background, 0, 0, 0);
    else al_clear_to_color(al_map_rgb(20, 20, 30));
    drawContent();

    if (time > INPUT_DELAY) {
        for (int i = 0; i < (int)buttons.size(); ++i)
           buttons[i].draw(font, buttonImg, buttonHoverImg, i == selected);
    }

    // 淡入
    if (time < FADE_TIME) {
        float alpha = 1.0f - (float)(time / FADE_TIME);
        ALLEGRO_COLOR c = fadeFrom;
        al_draw_filled_rectangle(0, 0, 1280, 720, al_map_rgba_f(c.r * alpha, c.g * alpha, c.b * alpha, alpha));
    }
}

void EndScene::drawText(TextSize size, ALLEGRO_COLOR color, float x, float y, int align, const std::string& zh, const std::string& en) const {
    if (ttf[size]) {
        al_draw_text(ttf[size], al_map_rgba(0, 0, 0, 200), x + 3, y + 3, align, zh.c_str());
        al_draw_text(ttf[size], color, x, y, align, zh.c_str());
    } else {
        drawTextScaled(font, color, x, y, BUILTIN_SCALE[size], align, en.c_str());
    }
}

void EndScene::drawPanel(float x, float y, float w, float h) const {
    al_draw_filled_rounded_rectangle(x, y, x + w, y + h, 12, 12, al_map_rgba(10, 12, 20, 170));
    al_draw_rounded_rectangle(x, y, x + w, y + h, 12, 12, al_map_rgba(220, 190, 120, 200), 2);
}