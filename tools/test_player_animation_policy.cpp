#include <cmath>
#include <cstdlib>
#include <iostream>
#include "PlayerAnimationPolicy.h"

static void expect(bool ok,const char*message){if(!ok){std::cerr<<"FAIL: "<<message<<"\n";std::exit(1);}}
static bool near(float a,float b){return std::abs(a-b)<0.0001f;}

int main(){
    constexpr float pi=3.14159265358979323846f;
    const auto idle=futbolnova::evaluatePlayerPose(futbolnova::PlayerAction::None,0.0f,pi*.5f,.5f);
    expect(near(idle.leftLegSwing,0.0f)&&near(idle.rightLegSwing,0.0f),"idle pose must keep legs still");
    expect(near(idle.armLift,0.0f)&&near(idle.torsoLean,0.0f),"idle pose must not retain action offsets");

    const auto run=futbolnova::evaluatePlayerPose(futbolnova::PlayerAction::None,1.0f,pi*.5f,.5f);
    expect(run.leftLegSwing>0.19f&&run.rightLegSwing<-.19f,"running legs must counter-swing");
    expect(run.armSwing<0.0f,"running arms must counter-swing against the left leg");

    const auto shot=futbolnova::evaluatePlayerPose(futbolnova::PlayerAction::Shot,0.0f,0.0f,.5f);
    const auto pass=futbolnova::evaluatePlayerPose(futbolnova::PlayerAction::Pass,0.0f,0.0f,.5f);
    expect(shot.rightLegSwing<-.80f,"shot must extend the kicking leg farther than a pass");
    expect(std::abs(pass.rightLegSwing)<std::abs(shot.rightLegSwing),"pass kick must be less forceful than shot");
    expect(shot.torsoLean>pass.torsoLean&&shot.armLift>0.0f,"shot must add body lean and arm balance");

    const auto dribble=futbolnova::evaluatePlayerPose(futbolnova::PlayerAction::Dribble,0.0f,0.0f,.25f);
    expect(dribble.leftLegSwing>0.0f&&dribble.rightLegSwing<0.0f,"dribble must animate alternating touches");

    const auto tackle=futbolnova::evaluatePlayerPose(futbolnova::PlayerAction::Tackle,0.0f,0.0f,.5f);
    expect(tackle.leftLegSwing<-.60f&&tackle.sideLean>0.0f,"tackle must extend a leg and lean the body");

    const auto dive=futbolnova::evaluatePlayerPose(futbolnova::PlayerAction::KeeperDive,0.0f,0.0f,.5f);
    expect(dive.armLift>.5f&&dive.sideLean>.3f,"goalkeeper dive must spread arms and lean laterally");

    const auto celebration=futbolnova::evaluatePlayerPose(futbolnova::PlayerAction::None,0.0f,pi*.5f,.5f,true);
    expect(near(celebration.armLift,.34f),"celebration must raise both arms");
    const auto clamped=futbolnova::evaluatePlayerPose(futbolnova::PlayerAction::Shot,0.0f,0.0f,2.0f);
    expect(near(clamped.rightLegSwing,0.0f),"animation progress must clamp to its supported range");

    std::cout<<"PASS: procedural locomotion, pass, shot, dribble, tackle, keeper dive and celebration poses.\n";
}
