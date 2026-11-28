#pragma once
#include <array>
#include <cstddef>
namespace futbolnova {
struct TeamMatchStatistics {
    int shots = 0;
    int shotsOnTarget = 0;
    int goals = 0;
    int goalkeeperSaves = 0;
    int passesAttempted = 0;
};
class MatchStatistics {
public:
    void reset() { teams_ = {}; }
    void recordPassAttempt(int team) {
        if (validTeam(team)) ++teams_[static_cast<std::size_t>(team)].passesAttempted;
    }
    void recordShot(int team, bool onTarget) {
        if (!validTeam(team)) return;
        auto &stats = teams_[static_cast<std::size_t>(team)];
        ++stats.shots;
        if (onTarget) ++stats.shotsOnTarget;
    }
    void recordGoal(int team) {
        if (validTeam(team)) ++teams_[static_cast<std::size_t>(team)].goals;
    }
    void recordSave(int team) {
        if (validTeam(team)) ++teams_[static_cast<std::size_t>(team)].goalkeeperSaves;
    }
    int value(int team, int metric) const {
        if (!validTeam(team)) return 0;
        const auto &stats = teams_[static_cast<std::size_t>(team)];
        switch (metric) {
            case 0: return stats.shots;
            case 1: return stats.shotsOnTarget;
            case 2: return stats.goals;
            case 3: return stats.goalkeeperSaves;
            case 4: return stats.passesAttempted;
            default: return 0;
        }
    }
private:
    static bool validTeam(int team) { return team == 0 || team == 1; }
    std::array<TeamMatchStatistics, 2> teams_{};
};
}  // namespace futbolnova
