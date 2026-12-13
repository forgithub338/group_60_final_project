#include "NPC.h"

namespace {
    constexpr float NPC_SIZE = 32;
    constexpr float TALK_RANGE = 24;

    const char* NAMES[] = { "李長老", "王鐵匠", "藥童小青" };
}

NPC::NPC(NpcId id, float x, float y) : Entity(x, y, NPC_SIZE, NPC_SIZE), id(id) {
    const ALLEGRO_COLOR colors[] = { al_map_rgb(230, 230, 230), al_map_rgb(230, 140, 60), al_map_rgb(90, 200, 120) };
    setColor(colors[(int)id]);
}

bool NPC::inTalkRange(const Rect& who) const {
    Rect range = { x - TALK_RANGE, y - TALK_RANGE, w + TALK_RANGE*2, h + TALK_RANGE*2 };
    return range.intersects(who);
}

const char* NPC::getName() const {
    return NAMES[(int)id];
}