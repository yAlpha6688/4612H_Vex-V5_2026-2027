#include "vex.h"

#include "vars.hpp"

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
     * @param wheelDiameter diameter of wheel in inches (default value --> `konstants::drive::wheelDiameter`)
     * @param gearRatio number of motor turns per 1 wheel turn (default value --> `konstants::drive::gearRatio`)
     * 
     * @returns Returns the number of degrees needed for the wheels to turn in order to trave `distance` inches 
     * 
     * @warning `wheelDiameter` cannot be `0`
     */
    double distance_to_degrees(double distance, double wheelDiameter = konstants::drive::wheelDiameter, double gearRatio = konstants::drive::gearRatio);

    /**
     * @brief Calibrates the given inertial and waits until it is finished
     * 
     * @param inertial the inertial that should be calibrated (default --> `konstants::drive::turnyTurn`)
     * 
     * @returns Nothing
     */
    void calibrateInertial(vex::inertial inertial = konstants::drive::turnyTurn);
}