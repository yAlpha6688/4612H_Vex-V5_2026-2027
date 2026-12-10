#include "vex.h"
#include "helpers.hpp"
#include "auton_drive.hpp"
#include "things.hpp"
#include "vars.hpp"

namespace drive{
    //drive basic function #1
    void basic(double distance, int maxSpeed) {
        const double target = helpers::distance_to_degrees(distance);
        const konstants::Direction direction = (distance < 0) ? konstants::Direction::backward : konstants::Direction::forward;
        double current = (things::driveMotorL1.position(vex::deg) + things::driveMotorR1.position(vex::deg)) / 2;
        things::DT.spin(vex::forward, maxSpeed, vex::pct);
        while (fabs(current-target) > basicTolerance) {
            current = (things::driveMotorL1.position(vex::deg) + things::driveMotorR1.position(vex::deg)) / 2;
            vex::wait(50, vex::msec);
        }
        things::DT.stop();
    }
}