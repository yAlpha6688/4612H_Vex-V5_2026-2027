#pragma once

namespace drive{
    //basic konstants
    constexpr int basicMaxSpeed = 50;

    //prop konstants
    constexpr double propDriveKP = 0.35;
    constexpr double propHeadingKP = 1.5;
    constexpr double propMinSpeed = 8;
    constexpr double propTolerance = 5;
    constexpr int propNumOvercorrections = 3;
    constexpr int propMaxSpeed = 50;

    /**
     * @brief Makes the drive base spin forward to travel a certain distance
     * 
     * @param distance distance for bot to travel
     * 
     * @warning No correction
     */
    void basic(double distance, int maxSpeed = basicMaxSpeed);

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
    void prop(double distance, bool headingCorrection = false, int maxSpeed = propMaxSpeed);

    /**
     * @brief Makes the drive base spin forward to travel a certain distance
     * 
     * @param distance distance for bot to travel
     * @param maxSpeed (Optional) maximum speed for bot to travel in percentage
     * 
     * @note Correction typically varies by ±1 inch
     * @note `maxSpeed` capped at 100
     * 
     * @warning no heading correction
     */
    void prop(double distance, int maxSpeed = propMaxSpeed);
}