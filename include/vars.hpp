#pragma once
#include "vex.h"

extern int autonSelector;

namespace konstants {
    //dt values
    inline const vex::brakeType driveStopMode = vex::coast;
    inline const vex::brakeType autonStopMode = vex::hold;

    //wheel values
    constexpr double pi = 3.14159265358979;
    constexpr double wheelDiameter = 3.25; //inches
    constexpr double gearRatio = 1.0; // motor turns per ONE wheel turn

    //lift values
    constexpr double liftUpSpeed = 30;
    constexpr double liftDownSpeed = 30;
    constexpr double liftRatio = 5; // motor turns per lift gear turn

    //intake values
    constexpr double suckSpeed = 80;

    //claw values
    constexpr double grabSpeed = 80;

    //other konstants
    constexpr double stickDeadband = 5;

    //directions
    enum class Direction {
        up,
        down,
        left,
        right,
        forward,
        backward
    };
}