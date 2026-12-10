#include "things.hpp"

vex::competition Competition;

namespace things {
    vex::brain thinkyThink;

    vex::motor driveMotorL1(vex::PORT2, vex::ratio18_1, true);
    vex::motor driveMotorL2(vex::PORT1, vex::ratio18_1, false);
    vex::motor driveMotorR1(vex::PORT10, vex::ratio18_1, false);
    vex::motor driveMotorR2(vex::PORT9, vex::ratio18_1, true);

    vex::motor_group leftDT(driveMotorL1, driveMotorL2);
    vex::motor_group rightDT(driveMotorR1, driveMotorR2);
    vex::motor_group DT(driveMotorL1, driveMotorL2, driveMotorR1, driveMotorR2);

    vex::inertial turnyTurn(vex::PORT8, vex::right);
    vex::controller clickyClick(vex::primary);

    vex::motor liftMotorL1(vex::PORT7, vex::ratio18_1, true);
    vex::motor liftMotorR1(vex::PORT6, vex::ratio18_1, false);
    vex::motor_group liftyLift(liftMotorL1, liftMotorR1);

    vex::motor grabbyGrab(vex::PORT19, false);
    vex::motor suckySuck1(vex::PORT11, false);

    vex::bumper pressyPress(thinkyThink.ThreeWirePort.H);

    vex::motor togglyToggle(vex::PORT12);
}
