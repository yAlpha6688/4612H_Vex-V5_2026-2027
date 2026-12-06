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

//competition
vex::competition fightyFight;
//brain
vex::brain things::thinkyThink;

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
    things::grabbyGrab.setMaxTorque(100, vex::percent);

    things::liftyLift.spin(vex::reverse, konstants::liftDownSpeed, vex::pct);
    vex::wait(300, vex::msec);
    things::liftyLift.stop();

    //autonSelector = helpers::auton_toggler();
}

/* auton */
void autonomous(void) {

    things::grabbyGrab.spin(vex::forward, 5, vex::pct);
    things::liftyLift.spin(vex::reverse, konstants::liftDownSpeed, vex::pct);
    vex::wait(250, vex::msec);
    things::liftyLift.stop();
    drive::basic(-4,100);
    macros::spin_toggle(2);
    macros::forward_turn_90(konstants::Direction::right);
    /*
    macros::spin_toggle(2);
    if (autonSelector == 0) macros::forward_turn_90(konstants::Direction::right);
    else if (autonSelector == 1) macros::forward_turn_90(konstants::Direction::left);
    */
    /*
    things::grabbyGrab.spin(vex::forward, 5, vex::pct);
    things::liftyLift.spin(vex::reverse, konstants::liftDownSpeed, vex::pct);
    vex::wait(250, vex::msec);
    things::liftyLift.stop();
    drive::basic(22, 100);
    things::liftyLift.spin(vex::reverse, 100, vex::pct);
    vex::wait(900, vex::msec);
    things::liftyLift.stop();
    things::grabbyGrab.spin(vex::reverse, 100, vex::pct);
    drive::basic(-6, 100);
    */
}

/* user control */
void usercontrol(void) {
    things::DT.setStopping(konstants::driveStopMode);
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
        yPressed = things::clickyClick.ButtonY.pressing();
        upPressed = things::clickyClick.ButtonUp.pressing();
        downPressed = things::clickyClick.ButtonDown.pressing();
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
    fightyFight.autonomous(autonomous);
    fightyFight.drivercontrol(usercontrol);

    pre_auton();

    //prevent main from exiting with an infinite loop
    while (true) {
        vex::wait(100, vex::msec);
    }
}
