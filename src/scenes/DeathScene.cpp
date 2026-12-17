#include "DeathScene.h"
#include "Text.h"
#include <allegro5/allegro_primitives.h>
#include <cmath>
#include <string>

enum { BTN_RESPAWN = 0, BTN_MENU = 1 };

DeathScene::DeathScene(const ALLEGRO_FONT* font, const RunStats& stats) 
    : EndScene(font, "assets/images/background/bg_death.png", al_map_rgb(0, 0, 0)), stats(stats) {
    buttons.emplace_back(TXT_BTN_RESPAWN, 510, 600);
    buttons.emplace_back(TXT_BTN_MENU,    770, 600);
}

void DeathScene::activate(int index) {
    if (index == BTN_RESPAWN) changeTo(SceneId::Resume);
    else if (index == BTN_MENU) changeTo(SceneId::Menu);
}

void DeathScene::drawContent() {
    // 背景
    al_draw_filled_rectangle(0, 0, 1280, 720, al_map_rgba(30, 0, 0, 90));

    // 標題
    float t = std::fmin(1.0f, (float)time);           // 0 → 1
    float titleY = 70 - 30 * (1 - t);
    drawText(LARGE, al_map_rgb(220, 70, 60), 640, titleY, ALLEGRO_ALIGN_CENTRE,
             TXT_DEATH_TITLE, TXT_DEATH_TITLE_EN);

    // 資訊面板
    drawPanel(400, 190, 480, 300);
    ALLEGRO_COLOR white = al_map_rgb(235, 230, 220);
    ALLEGRO_COLOR red = al_map_rgb(255, 120, 100);
    drawText(MEDIUM, red, 640, 220, ALLEGRO_ALIGN_CENTRE,
             textf(TXT_FMT_DEATH_LOSS, stats.lastLoss), textf(TXT_FMT_DEATH_LOSS_EN, stats.lastLoss));
    drawText(SMALL, white, 640, 290, ALLEGRO_ALIGN_CENTRE,
             textf(TXT_FMT_DEATH_REALM, stats.realmName.c_str()), textf(TXT_FMT_DEATH_REALM_EN, stats.realmLabel.c_str()));
    drawText(SMALL, white, 640, 330, ALLEGRO_ALIGN_CENTRE,
             textf(TXT_FMT_DEATH_COUNT, stats.deaths),
             textf(TXT_FMT_DEATH_COUNT_EN, stats.deaths));
    drawText(SMALL, al_map_rgb(190, 190, 170), 640, 400, ALLEGRO_ALIGN_CENTRE,
             TXT_DEATH_RESPAWN_NOTE, TXT_DEATH_RESPAWN_NOTE_EN);
    drawText(SMALL, al_map_rgb(190, 190, 170), 640, 435, ALLEGRO_ALIGN_CENTRE,
             TXT_DEATH_TRY_AGAIN, TXT_DEATH_TRY_AGAIN_EN);
    
}
