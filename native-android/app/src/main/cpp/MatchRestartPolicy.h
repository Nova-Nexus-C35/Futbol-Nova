#pragma once

#include <array>
#include <algorithm>
#include <functional>

namespace futbolnova {

enum class RestartType : int {
    None = 0,
    ThrowIn = 1,
    Corner = 2,
    GoalKick = 3,
    IndirectFreeKick = 4
};

struct RestartDecision {
    RestartType type;
    int team;
};

inline RestartDecision decideThrowIn(int lastTouchTeam) {
    return {RestartType::ThrowIn, lastTouchTeam == 0 ? 1 : 0};
}

inline bool isOffsideAtPass(
    float receiverX, float receiverZ, float ballX, float ballZ,
    const std::array<std::array<float, 2>, 11>& defenders,
    float attackDirection) {
    (void)receiverX;
    (void)ballX;
    const float receiverProgress = receiverZ * attackDirection;
    const float ballProgress = ballZ * attackDirection;
    if (receiverProgress <= 0.0f || receiverProgress <= ballProgress + 0.05f) return false;
    std::array<float, 11> defenderProgress{};
    for (std::size_t i = 0; i < defenders.size(); ++i)
        defenderProgress[i] = defenders[i][1] * attackDirection;
    std::sort(defenderProgress.begin(), defenderProgress.end(), std::greater<float>());
    return receiverProgress > defenderProgress[1] + 0.05f;
}

inline RestartDecision decideOffsideRestart(int offendingTeam) {
    return {RestartType::IndirectFreeKick, offendingTeam == 0 ? 1 : 0};
}

inline RestartDecision decideIndirectFreeKickGoal(int scoringTeam, int freeKickTeam) {
    if (scoringTeam == freeKickTeam) return {RestartType::GoalKick, 1 - scoringTeam};
    return {RestartType::Corner, scoringTeam};
}

inline RestartDecision decideGoalLineRestart(int lastTouchTeam, int defendingTeam) {
    if (lastTouchTeam == defendingTeam) {
        return {RestartType::Corner, defendingTeam == 0 ? 1 : 0};
    }
    return {RestartType::GoalKick, defendingTeam};
}

}  // namespace futbolnova
