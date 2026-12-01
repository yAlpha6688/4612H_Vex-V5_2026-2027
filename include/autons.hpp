#include "vex.h"
#include "vars.hpp"

namespace driveFuncs{
    //PID konstants
    constexpr double driveKP = 0.35;
    constexpr double headingKP = 1.5;

    //other values
    constexpr double minSpeed = 8;
    constexpr double tolerance = 5;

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
     * @param distance distance for bot to travel
     * @param headingCorrection (Optional) whether or not to correct heading
     * @param maxSpeed (Optional) maximum speed for bot to travel in percentage
     * 
     * @note Correction typically varies by ±1 inch
     * @note `maxSpeed` capped at 100
     * 
     * @warning setting `headingCorrection` to `true` sometimes causes bot to un controllably turn
     */
    void prop(double distance, bool headingCorrection = false, double maxSpeed = konstants::autonSpeed);
}