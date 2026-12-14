#ifndef ENDSCENE_H
#define ENDSCENE_H
#include "Scene.h"
#include "Button.h"
#include <allegro5/allegro_font.h>
#include <string>
#include <vector>

// 失敗畫面、勝利畫面的共同父類別
class EndScene : public Scene {
public:
    // fadeFrom：一開始從什麼顏色淡入（失敗 = 黑色，勝利 = 白光）
    EndScene(const ALLEGRO_FONT* font, const char* backgroundPath, ALLEGRO_COLOR fadeFrom);
    ~EndScene() override;

    void handleEvent(const ALLEGRO_EVENT& ev) override;
    void update(double dt) override;
    void draw() override;

protected:
    virtual void activate(int index) = 0;
    virtual void drawContent() = 0; // 子類別畫標題、面板文字、特效

    enum TextSize { SMALL, MEDIUM, LARGE };
    void drawText(TextSize size, ALLEGRO_COLOR color, float x, float y, int align, const std::string& zh, const std::string& en) const;
    void drawPanel(float x, float y, float w, float h) const;

    std::vector<Button> buttons;
    double time = 0;
    const ALLEGRO_FONT* font;

private:
    static constexpr double INPUT_DELAY = 0.8;
    static constexpr double FADE_TIME = 1.0;

    ALLEGRO_BITMAP* background = nullptr;
    ALLEGRO_BITMAP* buttonImg = nullptr;
    ALLEGRO_BITMAP* buttonHoverImg = nullptr;
    ALLEGRO_FONT* ttf[3] = {};
    ALLEGRO_COLOR fadeFrom;
    int selected = -1;
};

#endif
