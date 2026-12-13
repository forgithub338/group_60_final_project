#ifndef NPC_H
#define NPC_H
#include "Entity.h"

enum class NpcId { Elder, Smith, Herbalist };

class NPC : public Entity {
public:
    NPC(NpcId id, float x, float y);

    void update(double dt) override {}

    bool inTalkRange(const Rect& who) const;

    NpcId getId() const { return id; }
    const char* getName() const;

private:
    NpcId id;
};

#endif