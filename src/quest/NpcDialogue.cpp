#include "NpcDialogue.h"

namespace {
    // 主角「有沒有」某樣東西：背包裡、手上的武器、丹藥欄，任何一個有就算
    bool owns(const Player& p, const std::string& id) {
        return p.getInventory().count(id) > 0 || p.getWeapon() == id ||
               (p.getPillSlot().itemId == id && p.getPillSlot().count > 0);
    }

    DialogueScript elder(const SlimeQuest& q) {
        switch (q.getState()) {
        case SlimeQuest::State::NotStarted:
            return { {
                "你就是新來的弟子？老夫是青雲村的李長老。",
                "打怪、採集都能累積修為，修為滿了按 K 嘗試突破。",
                "山林裡的靈液怪最近作亂，替我除掉 3 隻吧！",
            }, DialogueAction::AcceptQuest };   // 講完自動接任務
        case SlimeQuest::State::Active:
            return { {
                "靈液怪還剩 " + std::to_string(q.remaining()) + " 隻，從村口傳送陣出去就是了。",
            } };
        case SlimeQuest::State::ReadyToTurnIn:
            return { {
                "做得好！這 3 顆回血丹和一點修為，收下吧。",
                "想變強，去找王鐵匠和藥童小青。",
            }, DialogueAction::TurnInQuest };   // 講完發獎勵
        case SlimeQuest::State::Done:
        default:
            return { { "築基的機緣在山林深處，小心鐵甲熊。" } };
        }
    }

    DialogueScript smith(const Player& p) {
        if (owns(p, "iron_sword") || owns(p, "fang_sword"))
            return { { "好劍！湊齊 4 狼牙、2 礦、1 狼皮，還能打一把狼牙劍。" } };
        return { {
            "喲，新面孔！刀劍工具都在我這煉器台打，站旁邊按 R。",
            "3 塊木材做採集斧，再加 1 顆狼牙就是礦鎬。",
            "有了礦鎬去挖靈石礦，3 塊礦配 2 塊木材就是鐵劍。",
        } };
    }

    DialogueScript herbalist(const Player& p) {
        if (owns(p, "foundation_pill") || p.foundationPillActive())
            return { { "到練氣三層再吃築基丹，突破成功率會大增！" } };
        return { {
            "師兄好～我是藥童小青。",
            "2 株靈草煉回血丹，再加 2 份靈液就是聚氣丹。",
            "築基丹要赤炎花、熊掌和 2 塊靈石礦，都在山林深處喔！",
        } };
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
