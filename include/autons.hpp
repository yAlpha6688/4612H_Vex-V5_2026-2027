#include "vex.h"
#include "vars.hpp"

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

namespace macros {
    /**
     * @brief Turns the toggle a certain number of times
     * 
     * @param numberOfTurns the number of turns to spin the toggle, up on field side; cannot be less than `1`
     * 
     * @note Bot should start with back to wall and in line with toggle
     */
    void spin_toggle(int numberOfTurns);
    
    namespace auton {
        /**
         * @brief Forward, turn 90°, forward into goal, drop 1 pin, move away back in line with starting center
         */
        void forward_turn_90(konstants::Direction direction);
    }
}