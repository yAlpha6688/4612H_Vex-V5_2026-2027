#pragma once

namespace drive{
    //basic konstants
    constexpr int basicMaxSpeed = 50;
    constexpr int basicTolerance = 5;

    /**
     * @brief Makes the drive base spin forward to travel a certain distance
     * 
     * @param distance distance for bot to travel
     * 
     * @warning No correction
     */
    void basic(double distance, int maxSpeed = basicMaxSpeed);
}