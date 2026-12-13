#ifndef PLAYSCENE_H
#define PLAYSCENE_H
#include "Scene.h"
#include "Player.h"
#include "Monster.h"
#include "Gatherable.h"    
#include "Crafting.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_font.h>
#include <string>
#include <vector>


class PlayScene : public Scene {
public:
    PlayScene(const ALLEGRO_FONT* font, int screenW, int screenH);
    ~PlayScene() override;

    void handleEvent(const ALLEGRO_EVENT& ev) override;
    void update(double dt) override;
    void draw() override;

private:
    void drawHud();
    void playerAttack();
    void updateGathering(double dt);

    void craftSelected();
    void useBagItem();
    void eatPill();

    void setMessage(const std::string& text);
    ALLEGRO_SAMPLE* createBeep();

    const ALLEGRO_FONT* font; 
    int screenW, screenH;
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
};
#endif