#include "MatchRestartPolicy.h"

#include <cassert>

int main() {
    using futbolnova::RestartType;

    const auto homeTouchedSideline = futbolnova::decideThrowIn(0);
    assert(homeTouchedSideline.type == RestartType::ThrowIn);
    assert(homeTouchedSideline.team == 1);

    const auto awayTouchedSideline = futbolnova::decideThrowIn(1);
    assert(awayTouchedSideline.type == RestartType::ThrowIn);
    assert(awayTouchedSideline.team == 0);

    const auto defenderTouched = futbolnova::decideGoalLineRestart(1, 1);
    assert(defenderTouched.type == RestartType::Corner);
    assert(defenderTouched.team == 0);

    const auto attackerTouched = futbolnova::decideGoalLineRestart(0, 1);
    assert(attackerTouched.type == RestartType::GoalKick);
    assert(attackerTouched.team == 1);

    const auto homeGoalKick = futbolnova::decideGoalLineRestart(1, 0);
    assert(homeGoalKick.type == RestartType::GoalKick);
    assert(homeGoalKick.team == 0);

    return 0;
}
