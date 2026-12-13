#include "AboutScene.h"
#include "UiText.h"
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <string>

AboutScene::AboutScene(const ALLEGRO_FONT* font)
    : font(font), backButton("BACK", 640, 640) {
    background     = al_load_bitmap("assets/images/background/bg_menu.png");
    buttonImg      = al_load_bitmap("assets/images/uiComponent/button.png");
    buttonHoverImg = al_load_bitmap("assets/images/uiComponent/button_hover.png");
}

AboutScene::~AboutScene() {
    al_destroy_bitmap(background);
    al_destroy_bitmap(buttonImg);
    al_destroy_bitmap(buttonHoverImg);
}

void AboutScene::handleEvent(const ALLEGRO_EVENT& ev) {
    if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
        int key = ev.keyboard.keycode;
        if (key == ALLEGRO_KEY_ESCAPE || key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_SPACE)
            changeTo(SceneId::Menu);
    } else if (ev.type == ALLEGRO_EVENT_MOUSE_AXES) {
        hover = backButton.contains(ev.mouse.x, ev.mouse.y);
    } else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_UP && ev.mouse.button == 1) {
        if (backButton.contains(ev.mouse.x, ev.mouse.y)) changeTo(SceneId::Menu);
    }
}

void AboutScene::update(double) {} 

void AboutScene::draw() {
    if (background) al_draw_bitmap(background, 0, 0, 0);
    else al_clear_to_color(al_map_rgb(40, 60, 80));

    al_draw_filled_rounded_rectangle(140, 40, 1140, 570, 16, 16, al_map_rgba(0, 0, 0, 170));

    ALLEGRO_COLOR gold  = al_map_rgb(255, 215, 90);
    ALLEGRO_COLOR white = al_map_rgb(235, 235, 235);

    drawTextScaled(font, gold, 640, 70, 4, ALLEGRO_ALIGN_CENTRE, "ABOUT");

    const char* lines[] = {
        "WenDao ZhuJi - a 2D cultivation RPG.",
        "Fight monsters, gather herbs and ore, craft pills and swords,",
        "and break through to Foundation Establishment to win.",
        "",
        "CONTROLS",
        "WASD move   Q attack   E gather (hold)   K breakthrough",
        "I bag   R craft   X eat pill   ESC back to menu",
        "",
        "CREDITS",
        "Programming: (your name / student ID)",
        "Engine: Allegro 5",
        "Art: AI-generated, see CREDITS.md",
    };
    float y = 130;
    for (const char* line : lines) {
        bool heading = std::string(line) == "CONTROLS" || std::string(line) == "CREDITS";
        drawTextScaled(font, heading ? gold : white, 640, y, 2, ALLEGRO_ALIGN_CENTRE, line);
        y += 32;
    }

    backButton.draw(font, buttonImg, buttonHoverImg, hover);
}
