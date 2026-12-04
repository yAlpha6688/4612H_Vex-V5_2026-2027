/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       ilikedogsx                                                */
/*    Created:      11/15/2026, 12:10:55 PM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"
#include "vars.hpp"
#include "helpers.hpp"
#include "autons.hpp"
#include "devices.hpp"

//competition
vex::competition fightyFight;
//brain
vex::brain thinkyThink;

/* variables */
int autonSelector = 0;

/* pre-auton */
void pre_auton(void) {
    //calibrate inertial
    helpers::calibrate_inertial();

    //drive train
    devices::DT.setStopping(konstants::autonStopMode);
    devices::DT.setMaxTorque(100, vex::percent);

    devices::liftyLift.setStopping(vex::hold);
    devices::liftyLift.setMaxTorque(100, vex::percent);

    devices::grabbyGrab.setStopping(vex::hold);
    devices::grabbyGrab.setMaxTorque(100, vex::percent);

    devices::suckySuck1.setStopping(vex::hold);
    devices::grabbyGrab.setMaxTorque(100, vex::percent);

    devices::liftyLift.spin(vex::reverse, konstants::liftDownSpeed, vex::pct);
    vex::wait(300, vex::msec);
    devices::liftyLift.stop();

    autonSelector = helpers::auton_toggler();
}

/* auton */
void autonomous(void) {
    devices::grabbyGrab.spin(vex::forward, 5, vex::pct);
    devices::liftyLift.spin(vex::reverse, konstants::liftDownSpeed, vex::pct);
    vex::wait(250, vex::msec);
    devices::liftyLift.stop();
    macros::spin_toggle(2);
    if (autonSelector == 0) macros::auton::forward_turn_90(konstants::Direction::right);
    else if (autonSelector == 1) macros::auton::forward_turn_90(konstants::Direction::left);
}

/* user control */
void usercontrol(void) {
    devices::DT.setStopping(konstants::driveStopMode);
    bool yPressed = false;
    bool upPressed = false;
    bool downPressed = false;
    bool yWasPressed = false;
    bool upWasPressed = false;
    bool downWasPressed = false;
    bool fastMode = false;
    double driveFactor = 1;
    double turnFactor = 1;
    while (true) {
        // Toggle only on the moment Y goes from released to pressed
        yPressed = devices::clickyClick.ButtonY.pressing();
        upPressed = devices::clickyClick.ButtonUp.pressing();
        downPressed = devices::clickyClick.ButtonDown.pressing();
        if (yPressed && !yWasPressed) fastMode = !fastMode;
        if (devices::clickyClick.ButtonL1.pressing()) devices::liftyLift.spin(vex::forward, konstants::liftUpSpeed, vex::pct);
        else if (devices::clickyClick.ButtonL2.pressing()) devices::liftyLift.spin(vex::reverse, konstants::liftDownSpeed, vex::pct);
        else devices::liftyLift.stop();
        if (devices::clickyClick.ButtonR1.pressing()) {
            devices::grabbyGrab.spin(vex::forward, konstants::grabSpeed, vex::pct);
            devices::suckySuck1.spin(vex::reverse, konstants::grabSpeed, vex::pct);
        }
        else if (devices::clickyClick.ButtonR2.pressing()) devices::grabbyGrab.spin(vex::reverse, konstants::grabSpeed, vex::pct);
        else devices::grabbyGrab.stop();
        if (devices::clickyClick.ButtonUp.pressing()) devices::suckySuck1.spin(vex::reverse, konstants::suckSpeed, vex::pct);
        else if (devices::clickyClick.ButtonDown.pressing()) devices::suckySuck1.spin(vex::forward, konstants::suckSpeed, vex::pct);
        else if (devices::clickyClick.ButtonX.pressing()) devices::suckySuck1.stop();
        yWasPressed = yPressed;
        upWasPressed = upPressed;
        downWasPressed = downPressed;
        if (fastMode) {
        driveFactor = 1.0;
        turnFactor = 0.5;
        }
        else {
        driveFactor = 0.4;
        turnFactor = 0.2;
        }
        double leftPower = (devices::clickyClick.Axis3.position() * driveFactor) - (devices::clickyClick.Axis1.position() * turnFactor);
        double rightPower = (devices::clickyClick.Axis3.position() * driveFactor) + (devices::clickyClick.Axis1.position() * turnFactor);
        if (fabs(leftPower) <= konstants::stickDeadband) leftPower = 0;
        if (fabs(rightPower) <= konstants::stickDeadband) rightPower = 0;
        devices::leftDT.spin(vex::forward, leftPower, vex::pct);
        devices::rightDT.spin(vex::forward, rightPower, vex::pct);
        vex::wait(20, vex::msec);
    }
}

/* main */
int main() {
    fightyFight.autonomous(autonomous);
    fightyFight.drivercontrol(usercontrol);

    pre_auton();

    //prevent main from exiting with an infinite loop
    while (true) {
        vex::wait(100, vex::msec);
    }
}
