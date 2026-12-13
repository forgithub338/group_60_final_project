#ifndef GAME_H
#define GAME_H
#include <allegro5/allegro.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_font.h>
#include <string>
#include <vector>
#include "Player.h"
#include "Monster.h"
#include "Gatherable.h"    
#include "Crafting.h"

class Game {
public:
    Game();
    ~Game();
    bool init();
    void run();

private:
    void handleEvent(const ALLEGRO_EVENT& ev);
    void update(double dt);
    void draw();
    void drawHud();
    void playerAttack();
    void updateGathering(double dt);

    void craftSelected();
    void useBagItem();
    void eatPill();

    void setMessage(const std::string& text);
    ALLEGRO_SAMPLE* createBeep();

    static constexpr int SCREEN_W = 1280;
    static constexpr int SCREEN_H = 720;
    static constexpr double FPS = 60.0;

    ALLEGRO_DISPLAY* display = nullptr;
    ALLEGRO_EVENT_QUEUE* queue = nullptr;
    ALLEGRO_TIMER* timer = nullptr;
    ALLEGRO_FONT* font = nullptr;
    ALLEGRO_SAMPLE* beep = nullptr;

    Player player;
    std::vector<Monster> monsters;
    std::vector<Gatherable> gatherables;

    std::string message;
    double messageTimer = 0;

    bool keys[ALLEGRO_KEY_MAX] = {};
    bool showInventory = false;
    bool showCrafting = false;
    int craftIndex = 0;
    int bagIndex = 0;
    bool running = true;
    bool needRedraw = false;
};
#endif