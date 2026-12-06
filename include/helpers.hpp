#pragma once
#include "vex.h"
#include "vars.hpp"
#include "things.hpp"

namespace helpers {
    /**
     * @brief Clamps `value` between `lo` and `hi`
     * 
     * @param value initial value
     * @param lo lower boundary for return value
     * @param hi upper boundary far return value
     * 
     * @returns Number closest to `value` that is between `lo` and `hi`
     */
    double clamp(double value, double lo, double hi);

    /**
     * @brief Changes distance needed to travel to degrees needed to turn
     * 
     * @param distance distance in inches to travel
     * 
     * @returns Returns the number of degrees needed for the wheels to turn in order to trave `distance` inches
     */
    double distance_to_degrees(double distance);

    /**
     * @brief Changes degrees needed to turn for bot to degrees needed for wheels
     * 
     * @param degreesToTurn number of degrees for bot to turn
     * 
     * @returns The number of degrees for wheel to turn in order for bot to turn `degreesToTurn` degrees
     */
    double turn_to_degrees(double degreesToTurn);

    /**
     * @brief Calibrates the given inertial and waits until it is finished
     * 
     * @param inertial the inertial that should be calibrated (default --> `konstants::drive::turnyTurn`)
     * 
     * @returns Nothing
     */
    void calibrate_inertial(vex::inertial& inertial = things::turnyTurn);

    /**
     * @brief toggle the auton; short press to change the auton and long press to confirm
     * 
     * @param bumper the bumper to use as the toggler
     * 
     * @returns Auton Number; 0 = Basic Right, 1 = Basic Left
     */
    int auton_toggler(vex::bumper& bumper = things::pressyPress);
}