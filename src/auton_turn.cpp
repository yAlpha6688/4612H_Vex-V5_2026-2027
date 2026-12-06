#include "vex.h"
#include "helpers.hpp"
#include "auton_turn.hpp"
#include "things.hpp"

namespace turn {
    void basic(konstants::Direction direction, double degree, int maxSpeed) {
        things::DT.setVelocity(maxSpeed, vex::pct);
        if (direction == konstants::Direction::right) {
            things::leftDT.spinFor(-helpers::turn_to_degrees(degree), vex::degrees, false);
            things::rightDT.spinFor(helpers::turn_to_degrees(degree), vex::degrees, true);
        }
        else if (direction == konstants::Direction::left) {
            things::leftDT.spinFor(helpers::turn_to_degrees(degree), vex::degrees, false);
            things::rightDT.spinFor(-helpers::turn_to_degrees(degree), vex::degrees, true);
        }
    }
    void basic(double degree, int maxSpeed) {
        things::DT.setVelocity(maxSpeed, vex::pct);
        things::leftDT.spinFor(-helpers::turn_to_degrees(degree), vex::degrees, false);
        things::rightDT.spinFor(helpers::turn_to_degrees(degree), vex::degrees, true);
    }
}