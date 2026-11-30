#pragma once
#include "vex.h"

namespace konstants {
    //dt values
    constexpr vex::brakeType driveStopMode = coast;
    constexpr vex::brakeType autonStopMode = hold;
    constexpr double autonSpeed = 50;

    //wheel values
    constexpr double pi = 3.14159265358979;
    constexpr double wheelDiameter = 3.25; //inches
    constexpr double gearRatio = 1.0; // motor turns per ONE wheel turn

    //lift values
    constexpr double liftUpSpeed = 30;
    constexpr double liftDownSpeed = 30;
    constexpr double liftRatio = 1.0;    // motor turns per lift gear turn

    //intake values
    constexpr double suckSpeed = 80;

    //claw values
    constexpr double grabSpeed = 80;

    //driveProp konstants
    namespace driveProp {
        //PID konstants
        constexpr double driveKP = 0.35;
        constexpr double headingKP = 1.5;

        //other values
        constexpr double minSpeed = 8;
        constexpr double tolerance = 5;
    }
    //other konstants
    constexpr double stickDeadband = 5;
}
namespace devices {
    //dt motors - all green cartridges
    inline vex::motor driveMotorL1(vex::PORT2, vex::ratio18_1, true);
    inline vex::motor driveMotorL2(vex::PORT1, vex::ratio18_1, false);
    inline vex::motor driveMotorR1(vex::PORT10, vex::ratio18_1, false);
    inline vex::motor driveMotorR2(vex::PORT9, vex::ratio18_1, true);

    //dt motor groups
    inline vex::motor_group leftDT(driveMotorL1, driveMotorL2);
    inline vex::motor_group rightDT(driveMotorR1, driveMotorR2);
    inline vex::motor_group dt(driveMotorL1, driveMotorL1, driveMotorR1, driveMotorR2);

    //inertial sensor
    inline vex::inertial turnyTurn(vex::PORT8, vex::right);
    //controller
    inline vex::controller clickyClick();

    //lift motors - both green cartridges
    inline vex::motor liftMotorL1(vex::PORT7, vex::ratio18_1, true   );
    inline vex::motor liftMotorR1(vex::PORT6, vex::ratio18_1, false  );

    //lift motor group
    inline vex::motor_group liftyLift(liftMotorL1,   liftMotorR1);

    //claw - no cartridge
    inline vex::motor grabbyGrab(vex::PORT20, false);

    //claw intake - no cartridge
    inline vex::motor suckySuck1(vex::PORT11, false);
}

/* vars */
namespace changings {
    //speed
    inline bool fastMode = false;
    inline double driveFactor = 1;
    inline double turnFactor = 1;

    //controller
    inline double fwrd = 0;
    inline double turn = 0;
    //currently pressed bools
    inline bool yPressed = false;
    inline bool upPressed = false;
    inline bool downPressed = false;

    //was pressed bools
    inline bool yWasPressed = false;
    inline bool upWasPressed = false;
    inline bool downWasPressed = false;
}