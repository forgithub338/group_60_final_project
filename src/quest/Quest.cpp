#include "Quest.h"
#include "Text.h"

void SlimeQuest::accept() {
    if (state == State::NotStarted) state = State::Active;
}

void SlimeQuest::onSlimeKilled() {
    if (state != State::Active) return;
    kills++;
    if (kills >= TARGET) state = State::ReadyToTurnIn;
}

void SlimeQuest::turnIn() {
    if (state == State::ReadyToTurnIn) state = State::Done;
}

std::string SlimeQuest::traceText() const {
     switch (state) {
        case State::Active:
            return textf(TXT_FMT_QUEST_KILL, kills, TARGET);
        case State::ReadyToTurnIn:
            return TXT_QUEST_RETURN;
        default:
            return "";   // 還沒接、已完成：不顯示
    }
}