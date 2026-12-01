#include "vex.h"
#include "vars.hpp"

namespace driveFuncs{
    /**
     * @brief Makes the drive base spin forward to travel a certain distance
     * 
     * @param distance distance for bot to travel
     * 
     * @warning No correction
     */
    void basic(double distance);

    /**
     * @brief Makes the drive base spin forward to travel a certain distance
     * 
     * @param 
     */
    void prop(double distance, bool headingCorrection = false, double maxSpeed = konstants::autonSpeed);
}