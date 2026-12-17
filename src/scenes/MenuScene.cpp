#include "MenuScene.h"
#include "Text.h"
#include "UiText.h"
#include "AudioManager.h"
#include <allegro5/allegro_image.h>
#include <cmath>
#include <cstdio>

enum { BTN_START = 0, BTN_ABOUT = 1, BTN_EXIT = 2 };

MenuScene::MenuScene(const ALLEGRO_FONT* font) : font(font) {
    background     = al_load_bitmap("assets/images/background/bg_menu.png");
    buttonImg      = al_load_bitmap("assets/images/uiComponent/button.png");
    buttonHoverImg = al_load_bitmap("assets/images/uiComponent/button_hover.png");
    if (!background || !buttonImg || !buttonHoverImg)
        std::fprintf(stderr, "MenuScene: some images failed to load (check paths)\n");

    buttons.emplace_back(TXT_BTN_START, 320, 340);
    buttons.emplace_back(TXT_BTN_ABOUT, 320, 450);
    buttons.emplace_back(TXT_BTN_EXIT,  320, 560);
}

MenuScene::~MenuScene() {
    al_destroy_bitmap(background);
    al_destroy_bitmap(buttonImg);
    al_destroy_bitmap(buttonHoverImg);
}

void MenuScene::activate(int index) {
    AudioManager::play("ui_confirm");    
    if (index == BTN_START) changeTo(SceneId::Play);
    else if (index == BTN_ABOUT) changeTo(SceneId::About);
    else if (index == BTN_EXIT) changeTo(SceneId::Quit);
}

void MenuScene::handleEvent(const ALLEGRO_EVENT& ev) {
    int count = (int)buttons.size();

    if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
        switch (ev.keyboard.keycode) {
        case ALLEGRO_KEY_UP:
        case ALLEGRO_KEY_W:
        case ALLEGRO_KEY_LEFT:
        case ALLEGRO_KEY_A:
            selected = (selected - 1 + count) % count;   
            AudioManager::play("ui_click");
            break;
        case ALLEGRO_KEY_DOWN:
        case ALLEGRO_KEY_S:
        case ALLEGRO_KEY_RIGHT:
        case ALLEGRO_KEY_D:
            selected = (selected + 1) % count; 
            AudioManager::play("ui_click");    
            break;
        case ALLEGRO_KEY_ENTER:
        case ALLEGRO_KEY_SPACE:
            activate(selected);
            break;
        case ALLEGRO_KEY_ESCAPE:
            changeTo(SceneId::Quit);                    
            break;
        }
    } else if (ev.type == ALLEGRO_EVENT_MOUSE_AXES) {
        for (int i = 0; i < count; ++i)
            if (buttons[i].contains(ev.mouse.x, ev.mouse.y) && selected != i) {
                selected = i;
                AudioManager::play("ui_click");
            }
    } else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_UP && ev.mouse.button == 1) {
        for (int i = 0; i < count; ++i)
            if (buttons[i].contains(ev.mouse.x, ev.mouse.y)) activate(i);
    }
}

void MenuScene::update(double dt) {
    time += dt;
}

void MenuScene::draw() {
    if (background) al_draw_bitmap(background, 0, 0, 0);
    else al_clear_to_color(al_map_rgb(40, 60, 80));

    float floatY = 6 * std::sin(time * 2.0);
    drawTextScaled(font, al_map_rgb(255, 235, 170), 320, 120 + floatY, 6, ALLEGRO_ALIGN_CENTRE, TXT_MENU_TITLE_1);
    drawTextScaled(font, al_map_rgb(255, 235, 170), 320, 175 + floatY, 6, ALLEGRO_ALIGN_CENTRE, TXT_MENU_TITLE_2);
    drawTextScaled(font, al_map_rgb(230, 240, 250), 320, 240, 2, ALLEGRO_ALIGN_CENTRE,
                   TXT_MENU_SUBTITLE);

    for (int i=0;i<static_cast<int>(buttons.size());i++) {
        buttons[i].draw(font, buttonImg, buttonHoverImg, i == selected);
    }

        drawTextScaled(font, al_map_rgb(220, 225, 235), 320, 680, 1.5f, ALLEGRO_ALIGN_CENTRE,
                   TXT_MENU_HINT);
}