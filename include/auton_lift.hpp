#pragma once
#include "vars.hpp"

namespace lift {
    //basic constants
    constexpr int basicUpSpeed = 30;
    constexpr int basicDownSpeed = 30;

    /**
     * @brief Makes the lift move
     * 
     * @param direction `up` or `down`. Tells the lift which way to move
     * @param inches distance for the lift to go
     * @param upSpeed speed for the lift to go when going up
     * @param downSpeed speed for the lift to go when going up
     * 
     * @warning No correction
     */
    void basic(konstants::Direction direction, double inches, double maxUpSpeed = basicUpSpeed, double maxDownSpeed = basicDownSpeed);
}