#include "DeathScene.h"
#include <allegro5/allegro_primitives.h>
#include <cmath>
#include <string>

enum { BTN_RESPAWN = 0, BTN_MENU = 1 };

DeathScene::DeathScene(const ALLEGRO_FONT* font, const RunStats& stats) 
    : EndScene(font, "assets/images/background/bg_death.png", al_map_rgb(0, 0, 0)), stats(stats) {
    buttons.emplace_back("RESPAWN", 510, 600);
    buttons.emplace_back("MENU",    770, 600);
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
             "身死道消", "YOU HAVE FALLEN");

    // 資訊面板
    drawPanel(400, 190, 480, 300);
    ALLEGRO_COLOR white = al_map_rgb(235, 230, 220);
    ALLEGRO_COLOR red = al_map_rgb(255, 120, 100);
    std::string loss = std::to_string(stats.lastLoss);
    drawText(MEDIUM, red, 640, 220, ALLEGRO_ALIGN_CENTRE,
             "修為散失 -" + loss, "Cultivation -" + loss);
    drawText(SMALL, white, 640, 290, ALLEGRO_ALIGN_CENTRE,
             "目前境界：" + stats.realmName, "Realm: " + stats.realmLabel);
    drawText(SMALL, white, 640, 330, ALLEGRO_ALIGN_CENTRE,
             "已隕落 " + std::to_string(stats.deaths) + " 次",
             "Deaths: " + std::to_string(stats.deaths));
    drawText(SMALL, al_map_rgb(190, 190, 170), 640, 400, ALLEGRO_ALIGN_CENTRE,
             "復活後將回到青雲村", "You will respawn in the village");
    drawText(SMALL, al_map_rgb(190, 190, 170), 640, 435, ALLEGRO_ALIGN_CENTRE,
             "道心不滅，再來一次", "Try again!");
    
}
