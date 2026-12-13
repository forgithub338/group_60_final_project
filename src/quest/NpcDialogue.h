#ifndef NPC_DIALOGUE_H
#define NPC_DIALOGUE_H
#include "NPC.h"
#include "Quest.h"
#include "Player.h"
#include <string>
#include <vector>

enum class DialogueAction { None, AcceptQuest, TurnInQuest };

struct DialogueScript {
    std::vector<std::string> lines;
    DialogueAction action = DialogueAction::None;
};

DialogueScript dialogueFor(NpcId id, const SlimeQuest& quest, const Player& player);

#endif