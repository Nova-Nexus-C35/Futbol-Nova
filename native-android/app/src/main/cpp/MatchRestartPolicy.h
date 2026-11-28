#pragma once

namespace futbolnova {

enum class RestartType : int {
    None = 0,
    ThrowIn = 1,
    Corner = 2,
    GoalKick = 3
};

struct RestartDecision {
    RestartType type;
    int team;
};

inline RestartDecision decideThrowIn(int lastTouchTeam) {
    return {RestartType::ThrowIn, lastTouchTeam == 0 ? 1 : 0};
}

inline RestartDecision decideGoalLineRestart(int lastTouchTeam, int defendingTeam) {
    if (lastTouchTeam == defendingTeam) {
        return {RestartType::Corner, defendingTeam == 0 ? 1 : 0};
    }
    return {RestartType::GoalKick, defendingTeam};
}

}  // namespace futbolnova
