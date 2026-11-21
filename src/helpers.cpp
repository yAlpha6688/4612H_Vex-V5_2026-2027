#include "vex.h"

#include "vars.hpp"
#include "helpers.hpp"

namespace helpers {
    double clamp(double value, double lo, double hi) {
        return fmax(lo, fmin(hi, value));
    }
    double distance_to_degrees(double distance, double wheelDiameter = konstants::drive::wheelDiameter, double gearRatio = konstants::drive::gearRatio) {
        double degrees = (distance * 360.0 * gearRatio) / (konstants::drive::pi * wheelDiameter);
        return degrees;
    }
    void calibrateInertial(vex::inertial inertial = konstants::drive::turnyTurn) {
        inertial.calibrate();
        while (inertial.isCalibrating()) {
            vex::wait(100, vex::msec);
        }
    }
}