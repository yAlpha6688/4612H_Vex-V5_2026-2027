#pragma once
#include "vars.hpp"

namespace turn {
    //basic constants
    constexpr int basicMaxSpeed = 50;

    /**
     * @brief Makes the bot turn the given amount
     * 
     * @param direction the direction for the bot to turn
     * @param degree number of degrees to turn; positive is right and negative is left
     * @param maxSpeed maximum speed of bot
     * 
     * @warning No correction
     */
    void basic(konstants::Direction direction, double degree, int maxSpeed = basicMaxSpeed);

    /**
     * @brief Makes the bot turn the given amount
     * 
     * @param degree number of degrees to turn; positive is right and negative is left
     * @param maxSpeed maximum speed of bot
     * 
     * @warning No correction
     */
    void basic(double degree, int maxSpeed = basicMaxSpeed);
}