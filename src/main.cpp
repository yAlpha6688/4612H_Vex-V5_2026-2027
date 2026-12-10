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
#include "macros.hpp"
#include "things.hpp"
#include "auton_drive.hpp"
#include "auton_turn.hpp"

//competition
extern vex::competition Competition;

/* variables */
int autonSelector = 0;

/* pre-auton */
void pre_auton(void) {
    //calibrate inertial
    helpers::calibrate_inertial();

    //drive train
    things::DT.setStopping(konstants::autonStopMode);
    things::DT.setMaxTorque(100, vex::percent);

    things::liftyLift.setStopping(vex::hold);
    things::liftyLift.setMaxTorque(100, vex::percent);

    things::grabbyGrab.setStopping(vex::hold);
    things::grabbyGrab.setMaxTorque(100, vex::percent);

    things::suckySuck1.setStopping(vex::hold);
    things::suckySuck1.setMaxTorque(100, vex::percent);

    things::liftyLift.spin(vex::reverse, konstants::liftDownSpeed, vex::pct);
    vex::wait(300, vex::msec);
    things::liftyLift.stop();

    //autonSelector = helpers::auton_toggler();
}

/* auton */
void autonomous(void) {

    things::grabbyGrab.spin(vex::forward, 10, vex::pct);
    things::leftDT.spin(vex::reverse, 50, vex::pct);
    vex::wait(250, vex::msec);
    things::leftDT.stop();
    macros::spin_toggle(1);
    drive::basic(16, 100);
    things::liftyLift.spin(vex::reverse, konstants::liftDownSpeed, vex::pct);
    vex::wait(500, vex::msec);
    things::grabbyGrab.spin(vex::reverse, 50, vex::pct);
    vex::wait(200, vex::msec);
    things::liftyLift.stop();
    drive::basic(-6);
}

/* user control */
void usercontrol(void) {
    things::clickyClick.rumble("-");
    things::DT.setStopping(konstants::driveStopMode);
    bool yWasPressed = false;
    bool aWasPressed = false;
    bool fastMode = false;
    double driveFactor = 1;
    double turnFactor = 1;
    while (true) {
        // Toggle only on the moment Y goes from released to pressed
        bool yPressed = things::clickyClick.ButtonY.pressing();
        bool aPressed = things::clickyClick.ButtonA.pressing();
        if (yPressed && !yWasPressed) fastMode = !fastMode;
        if (things::clickyClick.ButtonL1.pressing()) things::liftyLift.spin(vex::forward, konstants::liftUpSpeed, vex::pct);
        else if (things::clickyClick.ButtonL2.pressing()) things::liftyLift.spin(vex::reverse, konstants::liftDownSpeed, vex::pct);
        else things::liftyLift.stop();
        if (things::clickyClick.ButtonR1.pressing()) {
            things::grabbyGrab.spin(vex::forward, konstants::grabSpeed, vex::pct);
            things::suckySuck1.spin(vex::reverse, konstants::grabSpeed, vex::pct);
        }
        else if (things::clickyClick.ButtonR2.pressing()) things::grabbyGrab.spin(vex::reverse, konstants::grabSpeed, vex::pct);
        else things::grabbyGrab.stop();
        if (things::clickyClick.ButtonUp.pressing()) things::suckySuck1.spin(vex::reverse, konstants::suckSpeed, vex::pct);
        else if (things::clickyClick.ButtonDown.pressing()) things::suckySuck1.spin(vex::forward, konstants::suckSpeed, vex::pct);
        else if (things::clickyClick.ButtonX.pressing()) things::suckySuck1.stop();
        else if (things::clickyClick.ButtonR1.pressing()) things::suckySuck1.spin(vex::reverse, konstants::suckSpeed, vex::pct);
        yWasPressed = yPressed;
        aWasPressed = aPressed;
        if (fastMode) {
        driveFactor = 1.0;
        turnFactor = 0.5;
        }
        else {
        driveFactor = 0.4;
        turnFactor = 0.2;
        }
        double leftPower = (things::clickyClick.Axis3.position() * driveFactor) - (things::clickyClick.Axis1.position() * turnFactor);
        double rightPower = (things::clickyClick.Axis3.position() * driveFactor) + (things::clickyClick.Axis1.position() * turnFactor);
        if (fabs(leftPower) <= konstants::stickDeadband) leftPower = 0;
        if (fabs(rightPower) <= konstants::stickDeadband) rightPower = 0;
        things::leftDT.spin(vex::forward, leftPower, vex::pct);
        things::rightDT.spin(vex::forward, rightPower, vex::pct);
        vex::wait(20, vex::msec);
    }
}

/* main */
int main() {
    Competition.autonomous(autonomous);
    Competition.drivercontrol(usercontrol);

    pre_auton();

    //prevent main from exiting with an infinite loop
    while (true) {
        vex::wait(100, vex::msec);
    }
}
