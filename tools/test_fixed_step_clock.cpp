#include <cmath>
#include <cstdlib>
#include <iostream>
#include "FixedStepClock.h"
static void expect(bool ok,const char*message){if(!ok){std::cerr<<"FAIL: "<<message<<"\n";std::exit(1);}}
static bool near(float a,float b){return std::abs(a-b)<0.0002f;}
int main(){
 futbolnova::FixedStepClock clock;
 expect(clock.advance(futbolnova::FixedStepClock::stepSeconds)==1,"one 60 Hz frame produces one simulation step");
 expect(clock.advance(2.0f*futbolnova::FixedStepClock::stepSeconds)==2,"30 Hz rendering catches up with two stable steps");
 expect(clock.advance(.001f)==0,"sub-step frame time is accumulated without a partial physics step");
 expect(clock.advance(.02f)==1,"accumulated fractional time produces the next complete step");
 clock.reset();
 expect(near(clock.remainder(),0.0f),"pause/reset clears accumulated frame time");
 expect(clock.advance(1.0f)==4,"long stalls are bounded to four catch-up steps per frame");
 expect(clock.remainder()<futbolnova::FixedStepClock::stepSeconds,"long stalls discard excess whole steps and retain only a fraction");
 expect(clock.advance(-1.0f)==0,"negative frame time is rejected");
 expect(clock.advance(NAN)==0,"non-finite frame time is rejected");
 std::cout<<"PASS: match simulation uses bounded deterministic 60 Hz steps.\n";
}
