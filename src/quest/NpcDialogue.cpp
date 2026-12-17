#include "NpcDialogue.h"
#include "Text.h"

namespace {
    // 把 Text.h 裡的台詞陣列（const char* xxx[]）變成對話框要的 vector<string>
    template <size_t N>
    std::vector<std::string> lines(const char* const (&arr)[N]) {
        return std::vector<std::string>(arr, arr + N);
    }

    // 主角「有沒有」某樣東西：背包裡、手上的武器、丹藥欄，任何一個有就算
    bool owns(const Player& p, const std::string& id) {
        return p.getInventory().count(id) > 0 || p.getWeapon() == id ||
               (p.getPillSlot().itemId == id && p.getPillSlot().count > 0);
    }

    // 台詞內容都在 Text.h 的「NPC 對話」那一段
    DialogueScript elder(const SlimeQuest& q) {
        switch (q.getState()) {
        case SlimeQuest::State::NotStarted:
            return { lines(TXT_ELDER_GREET), DialogueAction::AcceptQuest };   // 講完自動接任務
        case SlimeQuest::State::Active:
            return { { textf(TXT_FMT_ELDER_ACTIVE, q.remaining()) } };
        case SlimeQuest::State::ReadyToTurnIn:
            return { lines(TXT_ELDER_TURN_IN), DialogueAction::TurnInQuest };   // 講完發獎勵
        case SlimeQuest::State::Done:
        default:
            return { { TXT_ELDER_DONE } };
        }
    }

    DialogueScript smith(const Player& p) {
        if (owns(p, "iron_sword") || owns(p, "fang_sword"))
            return { { TXT_SMITH_HAS_SWORD } };
        return { lines(TXT_SMITH_GREET) };
    }

    DialogueScript herbalist(const Player& p) {
        if (owns(p, "foundation_pill") || p.foundationPillActive())
            return { { TXT_HERBALIST_HAS_PILL } };
        return { lines(TXT_HERBALIST_GREET) };
    }
}

DialogueScript dialogueFor(NpcId npc, const SlimeQuest& quest, const Player& player) {
    switch (npc) {
        case NpcId::Elder:     return elder(quest);
        case NpcId::Smith:     return smith(player);
        case NpcId::Herbalist: return herbalist(player);
    }
    return {};
}
