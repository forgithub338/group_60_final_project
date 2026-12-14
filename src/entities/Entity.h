#ifndef ENTITY_H
#define ENTITY_H
#include <allegro5/allegro.h>

// 地圖上角色/物件的「畫圖倍率」：圖片畫成原本的幾倍大。
// 注意：只放大「畫出來的圖」，碰撞框（hitbox）各自在類別裡另外設定，
// 通常只包住腳底那一塊，這樣大圖也能穿過一格寬的小路、走到樹冠後面。
constexpr float SPRITE_SCALE = 2.0f;

struct Rect {
    float x, y, w, h;
    bool intersects(const Rect& o) const;
};

class Entity {
public:
    Entity (float x, float y, float w, float h);
    virtual ~Entity() = default;

    virtual void update(double dt) = 0;
    virtual void draw(float camX, float camY) const;

    Rect hitbox() const { return {x, y, w, h}; }
    void setPosition(float nx, float ny) { x = nx; y = ny; }
    float getX() const { return x; }
    float getY() const { return y; }
    float centerX() const { return x + w / 2; }
    float centerY() const { return y + h / 2; }
    // 圖片最上緣（世界座標）：名字、[E] 提示要畫在這上面。
    // 圖比碰撞框高的類別（NPC、採集物）會 override
    virtual float visualTop() const { return y; }

    bool isAlive() const { return alive; }
    void kill() { alive = false; }

    void setSprite(ALLEGRO_BITMAP* sprite) { this->sprite = sprite; }
    void setColor(ALLEGRO_COLOR color) { this->color = color; }

protected:
    float x, y, w, h;
    bool alive = true;

    ALLEGRO_BITMAP* sprite = nullptr;
    ALLEGRO_COLOR color = al_map_rgb(255, 0, 255);
};

#endif
