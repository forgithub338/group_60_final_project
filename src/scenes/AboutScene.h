#ifndef ABOUTSCENE_H
#define ABOUTSCENE_H
#include "Scene.h"
#include "Button.h"
#include <allegro5/allegro_font.h>

class AboutScene : public Scene {
public:
    explicit AboutScene(const ALLEGRO_FONT* font);
    ~AboutScene() override;

    void handleEvent(const ALLEGRO_EVENT& ev) override;
    void update(double dt) override;
    void draw() override;

private:
    const ALLEGRO_FONT* font;
    ALLEGRO_BITMAP* background = nullptr;
    ALLEGRO_BITMAP* buttonImg = nullptr;
    ALLEGRO_BITMAP* buttonHoverImg = nullptr;
    
    Button backButton;
    bool hover = false;
};

#endif