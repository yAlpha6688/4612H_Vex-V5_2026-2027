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

//competition
vex::competition fightyFight;
//brain
vex::brain thinkyThink;

/* pre-auton */
void pre_auton(void) {
    //calibrate inertial
    helpers::calibrateInertial();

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
}

/* auton */
void autonomous(void) {
    devices::grabbyGrab.spin(vex::forward, 5, vex::pct);
    devices::liftyLift.spin(vex::reverse, konstants::liftDownSpeed, vex::pct);
    devices::liftyLift.stop();
    drive::basic(3);
    drive::basic(-6, 100);
    devices::liftyLift.spinFor(vex::forward, 500, vex::msec);
    drive::basic(3);
    devices::liftyLift.spinFor(vex::reverse, 750, vex::msec);
    drive::basic(-6, 100);
    devices::liftyLift.spinFor(500, vex::msec);
    drive::prop(15, 100);
    devices::liftyLift.spinFor(vex::forward, 500, vex::msec);
    turn::basic(90, 50);
    devices::liftyLift.spinFor(vex::forward, 500, vex::msec);
    drive::basic(22, 100);
    devices::liftyLift.spin(vex::reverse, 100, vex::pct);
    vex::wait(750, vex::msec);
    devices::liftyLift.stop();
    devices::grabbyGrab.spin(vex::reverse, 100, vex::pct);
    drive::basic(-12, 100);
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
