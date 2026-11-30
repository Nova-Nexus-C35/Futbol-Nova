#pragma once
#include <algorithm>
#include <cmath>

namespace futbolnova {
enum class PlayerAction : int {
    None=0,
    Pass=1,
    Shot=2,
    Dribble=3,
    Tackle=4,
    KeeperDive=5
};

struct PlayerPose {
    float leftLegSwing=0.0f;
    float rightLegSwing=0.0f;
    float leftKneeLift=0.0f;
    float rightKneeLift=0.0f;
    float armSwing=0.0f;
    float armLift=0.0f;
    float torsoLean=0.0f;
    float sideLean=0.0f;
};

inline PlayerPose evaluatePlayerPose(PlayerAction action,float motion,float phase,float actionProgress,bool celebrating=false){
    constexpr float pi=3.14159265358979323846f;
    const float movement=std::clamp(motion,0.0f,1.0f);
    const float progress=std::clamp(actionProgress,0.0f,1.0f);
    const float weight=std::sin(progress*pi);
    PlayerPose pose{};
    pose.leftLegSwing=std::sin(phase)*(.20f*movement);
    pose.rightLegSwing=-pose.leftLegSwing;
    pose.leftKneeLift=std::max(0.0f,std::cos(phase))*(.10f*movement);
    pose.rightKneeLift=std::max(0.0f,std::cos(phase+pi))*(.10f*movement);
    pose.armSwing=-std::sin(phase)*(.17f*movement);

    switch(action){
        case PlayerAction::Pass:
            pose.leftLegSwing*=1.0f-weight;
            pose.rightLegSwing=-.44f*weight;
            pose.rightKneeLift=.16f*weight;
            pose.armLift=.08f*weight;
            pose.torsoLean=.11f*weight;
            break;
        case PlayerAction::Shot:
            pose.leftLegSwing*=1.0f-weight;
            pose.rightLegSwing=-.82f*weight;
            pose.rightKneeLift=.30f*weight;
            pose.leftKneeLift=.035f*weight;
            pose.armLift=.17f*weight;
            pose.torsoLean=.22f*weight;
            break;
        case PlayerAction::Dribble:
            pose.leftLegSwing+=std::sin(progress*2.0f*pi)*(.24f*weight);
            pose.rightLegSwing-=std::sin(progress*2.0f*pi)*(.24f*weight);
            pose.leftKneeLift+=.08f*weight;
            pose.rightKneeLift+=.08f*weight;
            break;
        case PlayerAction::Tackle:
            pose.leftLegSwing=-.66f*weight;
            pose.rightLegSwing=.16f*weight;
            pose.leftKneeLift=.12f*weight;
            pose.armLift=.26f*weight;
            pose.torsoLean=.24f*weight;
            pose.sideLean=.18f*weight;
            break;
        case PlayerAction::KeeperDive:
            pose.leftLegSwing=.18f*weight;
            pose.rightLegSwing=-.18f*weight;
            pose.armLift=.54f*weight;
            pose.sideLean=.36f*weight;
            pose.torsoLean=.12f*weight;
            break;
        case PlayerAction::None:
            break;
    }

    if(celebrating){
        pose.armLift=std::max(pose.armLift,.34f);
        pose.leftLegSwing+=std::sin(phase)*.12f;
        pose.rightLegSwing-=std::sin(phase)*.12f;
    }
    return pose;
}
}
