#pragma once
#include "vex.h"

namespace things {
    extern vex::brain thinkyThink;

    //dt motors - all green cartridges
    extern vex::motor driveMotorL1;
    extern vex::motor driveMotorL2;
    extern vex::motor driveMotorR1;
    extern vex::motor driveMotorR2;

    //dt motor groups
    extern vex::motor_group leftDT;
    extern vex::motor_group rightDT;
    extern vex::motor_group DT;

    //inertial sensor
    extern vex::inertial turnyTurn;
    //controller
    extern vex::controller clickyClick;

    //lift motors - both green cartridges
    extern vex::motor liftMotorL1;
    extern vex::motor liftMotorR1;

    //lift motor group
    extern vex::motor_group liftyLift;

    //claw - no cartridge
    extern vex::motor grabbyGrab;

    //claw intake - no cartridge
    extern vex::motor suckySuck1;

    //bumper
    extern vex::bumper pressyPress;

    //toggle
    extern vex::motor togglyToggle;
}