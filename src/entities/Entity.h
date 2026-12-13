#ifndef ENTITY_H
#define ENTITY_H
#include <allegro5/allegro.h>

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
