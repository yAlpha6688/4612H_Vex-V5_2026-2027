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
    void calibrateInertial(vex::inertial& inertial) {
        inertial.calibrate();
        while (inertial.isCalibrating()) {
            vex::wait(100, vex::msec);
        }
    }
}