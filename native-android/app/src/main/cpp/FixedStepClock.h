#pragma once
#include <algorithm>
#include <cmath>

namespace futbolnova {
// Bounded 60 Hz accumulator for stable match simulation on variable-refresh phones.
class FixedStepClock {
public:
    static constexpr float stepSeconds=1.0f/60.0f;
    static constexpr int maxStepsPerFrame=4;
    int advance(float elapsedSeconds){
        if(!std::isfinite(elapsedSeconds)||elapsedSeconds<0.0f)elapsedSeconds=0.0f;
        accumulator_+=std::min(elapsedSeconds,0.25f);
        int steps=0;
        while(accumulator_+1.0e-7f>=stepSeconds&&steps<maxStepsPerFrame){
            accumulator_-=stepSeconds;
            ++steps;
        }
        // Avoid the spiral of death after a long OS pause; retain only the fractional remainder.
        if(steps==maxStepsPerFrame&&accumulator_>=stepSeconds){
            accumulator_=std::fmod(accumulator_,stepSeconds);
            if(accumulator_>=stepSeconds-1.0e-6f)accumulator_=0.0f;
        }
        return steps;
    }
    void reset(){accumulator_=0.0f;}
    float remainder()const{return accumulator_;}
private:
    float accumulator_=0.0f;
};
}
