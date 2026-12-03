#include "vex.h"
#include "vars.hpp"
#include "helpers.hpp"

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
                timeCounter++;
                if (!bumperWasPressed) {
                    devices::clickyClick.rumble(".");
                    devices::clickyClick.Screen.setCursor(1,1);
                    devices::clickyClick.Screen.clearLine();
                    if (autonCounter == 0) devices::clickyClick.Screen.print("Basic Right");
                    else devices::clickyClick.Screen.print("Basic Left");
                }
                bumperWasPressed = true;
            }
            else {
                timeCounter = 0;
                if (bumperWasPressed) {
                    autonCounter = (autonCounter == 0) ? 1 : 0;
                }
                bumperWasPressed = false;
            }
            vex::wait(99, vex::msec);
        }
        devices::clickyClick.rumble("--");
        return(autonCounter);
    }
}