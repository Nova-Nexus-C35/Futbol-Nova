#include <cmath>
#include <cstdlib>
#include <iostream>
#include "PlayerMotionPolicy.h"
static void expect(bool ok,const char*message){if(!ok){std::cerr<<"FAIL: "<<message<<"\n";std::exit(1);}}
static bool near(float a,float b){return std::abs(a-b)<0.0001f;}
int main(){
 constexpr float pi=3.14159265358979323846f;
 expect(near(futbolnova::facingYawFromVelocity(0,-1,1),0),"northbound player faces -Z");
 expect(near(futbolnova::facingYawFromVelocity(0,1,0),pi),"southbound player faces +Z");
 expect(near(futbolnova::facingYawFromVelocity(1,0,0),pi*.5f),"eastbound player faces +X");
 expect(near(futbolnova::facingYawFromVelocity(-1,0,0),-pi*.5f),"westbound player faces -X");
 expect(near(futbolnova::facingYawFromVelocity(0,0,.73f),.73f),"stationary player retains facing");
 expect(near(std::abs(futbolnova::rotateFacingHalfTurn(0)),pi),"half-time rotates a north-facing player by 180 degrees");
 expect(near(std::abs(futbolnova::rotateFacingHalfTurn(pi)),0),"half-time rotates a south-facing player by 180 degrees");
 std::cout<<"PASS: player facing follows movement and changes ends at half-time.\n";
}
