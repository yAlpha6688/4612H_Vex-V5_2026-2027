#include "things.hpp"
#include "macros.hpp"
#include "auton_drive.hpp"
#include "auton_turn.hpp"

namespace macros {
    void spin_toggle(int numberOfTurns) {
        for (int i = 0; i < numberOfTurns; i++) {
            things::togglyToggle.spin(vex::forward, 100, vex::pct);
            vex::wait(250, vex::msec);
        }
        things::togglyToggle.stop();
    }
    void forward_turn_90(konstants::Direction direction) {
        //drive::prop(15, 100);
        things::liftyLift.spinFor(vex::forward, 500, vex::msec);
        if (direction == konstants::Direction::right) turn::basic(90);
        else if (direction == konstants::Direction::left) turn::basic(-90);
        drive::basic(22, 100);
        things::liftyLift.spin(vex::reverse, 100, vex::pct);
        vex::wait(900, vex::msec);
        things::liftyLift.stop();
        things::grabbyGrab.spin(vex::reverse, 100, vex::pct);
        //drive::prop(-22, 100);
    }
}