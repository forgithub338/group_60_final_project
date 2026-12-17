#include "VictoryScene.h"
#include "Text.h"
#include <allegro5/allegro_primitives.h>
#include <cmath>
#include <cstdio>
#include <string>

enum { BTN_REPLAY = 0, BTN_MENU = 1 };

VictoryScene::VictoryScene(const ALLEGRO_FONT* font, const RunStats& stats) 
    : EndScene(font, "assets/images/background/bg_victory.png", al_map_rgb(255, 255, 255)), stats(stats) {
    buttons.emplace_back(TXT_BTN_REPLAY, 1080, 420, 280, 96);
    buttons.emplace_back(TXT_BTN_MENU, 1080, 540, 280, 96);
}

void VictoryScene::activate(int index) {
    if (index == BTN_REPLAY) changeTo(SceneId::Play);
    else if (index == BTN_MENU) changeTo(SceneId::Menu);
}

void VictoryScene::drawContent() {
    // 金色光點
    for (int i = 0; i < 40; ++i) {
        float speed = 30 + (i % 4) * 15;                               // 每顆速度不同
        float y = 740 - std::fmod(i * 53.0f + time * speed, 780.0f);
        float x = std::fmod(i * 97.0f, 1280.0f) + 12 * std::sin(time * 1.5 + i);   // 左右輕輕飄
        float glow = 0.5f + 0.5f * std::sin(time * 3 + i);             // 一閃一閃
        al_draw_filled_circle(x, y, 2 + (i % 3), al_map_rgba_f(1.0f * glow, 0.85f * glow, 0.4f * glow, glow));
    }

    // 半透明深色帶(標題背景)
    al_draw_filled_rectangle(0, 30, 1280, 170, al_map_rgba(10, 10, 20, 150));
    
    // 標題(上下浮動效果)
    float floatY = 4 * std::sin(time * 2.0);
    drawText(LARGE, al_map_rgb(255, 215, 90), 640, 50 + floatY, ALLEGRO_ALIGN_CENTRE,
            TXT_VICTORY_TITLE, TXT_VICTORY_TITLE_EN);
    drawText(SMALL, al_map_rgb(240, 235, 215), 640, 125, ALLEGRO_ALIGN_CENTRE,
            TXT_VICTORY_SUBTITLE, TXT_VICTORY_SUBTITLE_EN);
    
    // 資訊面板
    drawPanel(40, 250, 340, 320);
    ALLEGRO_COLOR gold = al_map_rgb(255, 215, 90);
    ALLEGRO_COLOR white = al_map_rgb(235, 230, 220);
    drawText(MEDIUM, gold, 210, 270, ALLEGRO_ALIGN_CENTRE, TXT_VICTORY_RECORD, TXT_VICTORY_RECORD_EN);

    int total = (int)stats.playTime;
    char timeText[16];
    std::snprintf(timeText, sizeof(timeText), TXT_FMT_VICTORY_TIME, total / 60, total % 60);
    
    struct Row { const char* zh; const char* en; std::string value; };
    Row rows[] = {
        { TXT_VICTORY_ROW_TIME,   TXT_VICTORY_ROW_TIME_EN,   timeText },
        { TXT_VICTORY_ROW_KILLS,  TXT_VICTORY_ROW_KILLS_EN,  std::to_string(stats.kills) },
        { TXT_VICTORY_ROW_DEATHS, TXT_VICTORY_ROW_DEATHS_EN, std::to_string(stats.deaths) },
        { TXT_VICTORY_ROW_FAILED, TXT_VICTORY_ROW_FAILED_EN, std::to_string(stats.failedBreakthroughs) },
    };

    float y = 340;
    for (const Row& r : rows) {
        drawText(SMALL, white, 70, y, 0, r.zh, r.en);
        drawText(SMALL, gold, 350, y, ALLEGRO_ALIGN_RIGHT, r.value, r.value);
        y += 50;
    }
}