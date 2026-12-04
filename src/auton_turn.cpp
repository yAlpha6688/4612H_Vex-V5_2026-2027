#include "vex.h"
#include "helpers.hpp"
#include "auton_turn.hpp"
#include "devices.hpp"

namespace turn {
    void basic(konstants::Direction direction, double degree, int maxSpeed) {
        devices::DT.setVelocity(maxSpeed, vex::pct);
        if (direction == konstants::Direction::right) {
            devices::leftDT.spinFor(-helpers::turn_to_degrees(degree), vex::degrees, false);
            devices::rightDT.spinFor(helpers::turn_to_degrees(degree), vex::degrees, true);
        }
        else if (direction == konstants::Direction::left) {
            devices::leftDT.spinFor(helpers::turn_to_degrees(degree), vex::degrees, false);
            devices::rightDT.spinFor(-helpers::turn_to_degrees(degree), vex::degrees, true);
        }
    }
    void basic(double degree, int maxSpeed) {
        devices::DT.setVelocity(maxSpeed, vex::pct);
        devices::leftDT.spinFor(-helpers::turn_to_degrees(degree), vex::degrees, false);
        devices::rightDT.spinFor(helpers::turn_to_degrees(degree), vex::degrees, true);
    }
}