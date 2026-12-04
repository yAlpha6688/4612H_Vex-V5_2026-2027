#pragma once
#include "vex.h"

namespace devices {
    //brain
    extern vex::brain thinkyThink;

    //dt motors - all green cartridges
    inline vex::motor driveMotorL1(vex::PORT2, vex::ratio18_1, true);
    inline vex::motor driveMotorL2(vex::PORT1, vex::ratio18_1, false);
    inline vex::motor driveMotorR1(vex::PORT10, vex::ratio18_1, false);
    inline vex::motor driveMotorR2(vex::PORT9, vex::ratio18_1, true);

    //dt motor groups
    inline vex::motor_group leftDT(driveMotorL1, driveMotorL2);
    inline vex::motor_group rightDT(driveMotorR1, driveMotorR2);
    inline vex::motor_group DT(driveMotorL1, driveMotorL1, driveMotorR1, driveMotorR2);

    //inertial sensor
    inline vex::inertial turnyTurn(vex::PORT8, vex::right);
    //controller
    inline vex::controller clickyClick(vex::primary);

    //lift motors - both green cartridges
    inline vex::motor liftMotorL1(vex::PORT7, vex::ratio18_1, true   );
    inline vex::motor liftMotorR1(vex::PORT6, vex::ratio18_1, false  );

    //lift motor group
    inline vex::motor_group liftyLift(liftMotorL1,   liftMotorR1);

    //claw - no cartridge
    inline vex::motor grabbyGrab(vex::PORT20, false);

    //claw intake - no cartridge
    inline vex::motor suckySuck1(vex::PORT11, false);

    //bumper
    inline vex::bumper pressyPress(thinkyThink.ThreeWirePort.H);
}