#include "vex.h"
#include "vars.hpp"
#include "helpers.hpp"
#include "things.hpp"

namespace helpers {
    double clamp(double value, double lo, double hi) {
        return fmax(lo, fmin(hi, value));
    }
    double distance_to_degrees(double distance) {
        return (distance * 360.0 * konstants::gearRatio) / (konstants::pi * konstants::wheelDiameter);
    }
    double turn_to_degrees(double degreesToTurn) {
        double distanceForWheels = 11 * konstants::pi * degreesToTurn / 360;
        return distance_to_degrees(distanceForWheels);
    }
    void calibrate_inertial(vex::inertial& inertial) {
        inertial.calibrate();
        while (inertial.isCalibrating()) {
            vex::wait(100, vex::msec);
        }
    }
    int auton_toggler(vex::bumper& bumper) {
        int timeCounter = 0;
        int autonCounter = 0;
        bool bumperWasPressed = false;
        while (timeCounter < 30) {
            if (bumper.pressing()) {
                ++timeCounter;
                bumperWasPressed = true;
            }
            else {
                timeCounter = 0;
                if (bumperWasPressed) {
                    autonCounter = (autonCounter == 0) ? 1 : 0;
                    things::clickyClick.rumble(".");
                    things::clickyClick.Screen.setCursor(1,1);
                    things::clickyClick.Screen.clearLine();
                    if (autonCounter == 0) things::clickyClick.Screen.print("Basic Right");
                    else things::clickyClick.Screen.print("Basic Left");
                }
                bumperWasPressed = false;
            }
            vex::wait(99, vex::msec);
        }
        things::clickyClick.rumble("--");
        return(autonCounter);
    }
}