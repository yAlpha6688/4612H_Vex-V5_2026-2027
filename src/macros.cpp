#include "devices.hpp"
#include "macros.hpp"
#include "auton_drive.hpp"
#include "auton_turn.hpp"

namespace macros {
    void spin_toggle(int numberOfTurns) {
        drive::basic(3);
        drive::basic(-6, 100);
        devices::liftyLift.spinFor(vex::forward, 500, vex::msec);
        for (int i = 1; i < numberOfTurns; i++) {
            drive::basic(3);
            devices::liftyLift.spinFor(vex::reverse, 750, vex::msec);
            drive::basic(-6, 100);
            devices::liftyLift.spinFor(vex::forward, 500, vex::msec);
        }
    }
    namespace auton {
        void forward_turn_90(konstants::Direction direction) {
            drive::prop(15, 100);
            devices::liftyLift.spinFor(vex::forward, 500, vex::msec);
            if (direction == konstants::Direction::right) turn::basic(90);
            else if (direction == konstants::Direction::left) turn::basic(-90);
            drive::basic(22, 100);
            devices::liftyLift.spin(vex::reverse, 100, vex::pct);
            vex::wait(900, vex::msec);
            devices::liftyLift.stop();
            devices::grabbyGrab.spin(vex::reverse, 100, vex::pct);
            drive::prop(-22, 100);
        }
    }
}