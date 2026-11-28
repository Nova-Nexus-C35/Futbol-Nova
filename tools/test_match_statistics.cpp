#include "MatchStatistics.h"
#include <cassert>
int main() {
    futbolnova::MatchStatistics stats;
    assert(stats.value(0, 0) == 0);
    assert(stats.value(1, 4) == 0);
    stats.recordShot(0, true);
    stats.recordShot(0, false);
    stats.recordShot(1, true);
    stats.recordGoal(0);
    stats.recordSave(1);
    stats.recordPassAttempt(0);
    stats.recordPassAttempt(1);
    assert(stats.value(0, 0) == 2);
    assert(stats.value(0, 1) == 1);
    assert(stats.value(0, 2) == 1);
    assert(stats.value(0, 3) == 0);
    assert(stats.value(0, 4) == 1);
    assert(stats.value(1, 0) == 1);
    assert(stats.value(1, 1) == 1);
    assert(stats.value(1, 3) == 1);
    assert(stats.value(1, 4) == 1);
    stats.recordShot(2, true);
    stats.recordGoal(-1);
    assert(stats.value(0, 0) == 2);
    assert(stats.value(1, 2) == 0);
    assert(stats.value(2, 0) == 0);
    assert(stats.value(0, 99) == 0);
    stats.reset();
    for (int team = 0; team < 2; ++team)
        for (int metric = 0; metric < 5; ++metric)
            assert(stats.value(team, metric) == 0);
    return 0;
}
