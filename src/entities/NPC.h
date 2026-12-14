#ifndef NPC_H
#define NPC_H
#include "Entity.h"

enum class NpcId { Elder, Smith, Herbalist };

class NPC : public Entity {
public:
    NPC(NpcId id, float x, float y);

    void update(double dt) override {}
    // 圖放大 SPRITE_SCALE 倍、底部對齊碰撞框（碰撞框只是腳底那一塊）
    void draw(float camX, float camY) const override;
    float visualTop() const override;

    bool inTalkRange(const Rect& who) const;

    NpcId getId() const { return id; }
    const char* getName() const;

private:
    NpcId id;
};

#endif
