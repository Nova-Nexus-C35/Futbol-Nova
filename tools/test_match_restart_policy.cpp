#include "MatchRestartPolicy.h"

#include <cassert>
#include <array>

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

    const std::array<std::array<float,2>,11> defenders = {{{0,40},{0,35},{0,30},{0,25},{0,20},{0,15},{0,10},{0,5},{0,4},{0,3},{0,2}}};
    assert(futbolnova::isOffsideAtPass(0,41,0,10,defenders,1.0f));
    assert(!futbolnova::isOffsideAtPass(0,3,0,0,defenders,1.0f));
    assert(!futbolnova::isOffsideAtPass(0,41,0,41,defenders,1.0f));
    assert(!futbolnova::isOffsideAtPass(0,-1,0,-10,defenders,1.0f));
    const std::array<std::array<float,2>,11> reversedDefenders = {{{0,-40},{0,-35},{0,-30},{0,-25},{0,-20},{0,-15},{0,-10},{0,-5},{0,-4},{0,-3},{0,-2}}};
    assert(futbolnova::isOffsideAtPass(0,-41,0,-10,reversedDefenders,-1.0f));
    const auto directIndirectGoal = futbolnova::decideIndirectFreeKickGoal(0,0);
    assert(directIndirectGoal.type == RestartType::GoalKick && directIndirectGoal.team == 1);
    const auto ownGoalFromIndirect = futbolnova::decideIndirectFreeKickGoal(1,0);
    assert(ownGoalFromIndirect.type == RestartType::Corner && ownGoalFromIndirect.team == 1);
    const auto offside = futbolnova::decideOffsideRestart(0);
    assert(offside.type == RestartType::IndirectFreeKick && offside.team == 1);

    return 0;
}
