#include "vex.h"

#include "vars.hpp"
#include "helpers.hpp"

namespace helpers {
    double clamp(double value, double lo, double hi) {
        return fmax(lo, fmin(hi, value));
    }
    double distance_to_degrees(double distance) {
        double degrees = (distance * 360.0 * konstants::gearRatio) / (konstants::pi * konstants::wheelDiameter);
        return degrees;
    }
    void calibrateInertial(vex::inertial inertial) {
        inertial.calibrate();
        while (inertial.isCalibrating()) {
            vex::wait(100, vex::msec);
        }
    }
}