#ifndef QUEST_H
#define QUEST_H
#include <string>

class SlimeQuest {
public:
    enum class State { NotStarted, Active, ReadyToTurnIn, Done };

    static constexpr int TARGET = 3;
    static constexpr int REWARD_PILLS = 3;
    static constexpr int REWARD_CULTIVATION = 30;

    void accept();
    void onSlimeKilled();
    void turnIn();

    State getState() const { return state; }
    int getKills() const { return kills; }
    int remaining() const { return TARGET - kills; }
 
    std::string traceText() const;

private:
    State state = State::NotStarted;
    int kills = 0;
};

#endif