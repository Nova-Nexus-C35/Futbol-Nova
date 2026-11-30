#pragma once
#include <cmath>

namespace futbolnova {
// Yaw convention used by the OpenGL player rig: 0 faces -Z, +PI faces +Z.
inline float facingYawFromVelocity(float dx,float dz,float currentYaw,float minSpeed=0.05f){
    if((dx*dx+dz*dz)<(minSpeed*minSpeed))return currentYaw;
    return std::atan2(dx,-dz);
}
inline float rotateFacingHalfTurn(float yaw){
    constexpr float pi=3.14159265358979323846f;
    constexpr float tau=6.28318530717958647692f;
    return std::remainder(yaw+pi,tau);
}
}
