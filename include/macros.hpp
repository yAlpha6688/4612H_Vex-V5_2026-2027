#pragma once
#include "vars.hpp"

namespace macros {
    /**
     * @brief Turns the toggle a certain number of times
     * 
     * @param numberOfTurns the number of turns to spin the toggle, up on field side; cannot be less than `1`
     * 
     * @note Bot should start with back to wall and in line with toggle
     */
    void spin_toggle(int numberOfTurns);

    /**
     * @brief Forward, turn 90°, forward into goal, drop 1 pin, move away back in line with starting center
     */
    void forward_turn_90(konstants::Direction direction);
}