#ifndef MENUSCENE_H
#define MENUSCENE_H
#include "Scene.h"
#include "Button.h"
#include <allegro5/allegro_font.h>
#include <vector>

class MenuScene : public Scene {
public:
    explicit MenuScene(const ALLEGRO_FONT* font);
    ~MenuScene() override;

    void handleEvent(const ALLEGRO_EVENT& ev) override;
    void update(double dt) override;
    void draw() override;

private:
    void activate(int index);

    const ALLEGRO_FONT* font;
    ALLEGRO_BITMAP* background = nullptr;
    ALLEGRO_BITMAP* buttonImg = nullptr;
    ALLEGRO_BITMAP* buttonHoverImg = nullptr;

    std::vector<Button> buttons;
    int selected = 0;
    double time = 0;
};

#endif