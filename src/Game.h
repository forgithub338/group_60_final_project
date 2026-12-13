#ifndef GAME_H
#define GAME_H
#include "Scene.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <memory>

class Game {
public:
    Game() {};
    ~Game();
    bool init();
    void run();

private:
    void switchTo(SceneId id);

    static constexpr int SCREEN_W = 1280;
    static constexpr int SCREEN_H = 720;
    static constexpr double FPS = 60.0;

    ALLEGRO_DISPLAY* display = nullptr;
    ALLEGRO_EVENT_QUEUE* queue = nullptr;
    ALLEGRO_TIMER* timer = nullptr;
    ALLEGRO_FONT* font = nullptr;

    std::unique_ptr<Scene> scene;

    bool running = true;
    bool needRedraw = false;
};
#endif