#include "Quest.h"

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
            return "任務：擊敗靈液怪 " + std::to_string(kills) + "/" + std::to_string(TARGET);
        case State::ReadyToTurnIn:
            return "任務：回村找李長老回報";
        default:
            return "";   // 還沒接、已完成：不顯示
    }
}