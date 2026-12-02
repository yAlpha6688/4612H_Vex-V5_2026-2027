#include "vex.h"
#include "helpers.hpp"
#include "autons.hpp"

namespace drive{
    //functions
    void basic(double distance) {
        double target = helpers::distance_to_degrees(distance);
        devices::DT.spinFor(target, vex::degrees);
    }
}