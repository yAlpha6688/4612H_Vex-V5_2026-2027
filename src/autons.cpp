#include "vex.h"
#include "helpers.hpp"
#include "autons.hpp"

namespace drive{
    //PID konstants
    constexpr double driveKP = 0.35;
    constexpr double headingKP = 1.5;

    //other values
    constexpr double minSpeed = 8;
    constexpr double tolerance = 5;

    //functions
    void basic(double distance) {
        double target = helpers::distance_to_degrees(distance);
        devices::DT.spinFor(target, vex::degrees);
    }
}