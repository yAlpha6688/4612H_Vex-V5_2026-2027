#include "vex.h"
#include "helpers.hpp"
#include "autons.hpp"
#include "devices.hpp"

namespace drive{
    //functions
    void basic(double distance, int maxSpeed) {
        double target = helpers::distance_to_degrees(distance);
        devices::DT.setVelocity(maxSpeed, vex::pct);
        devices::DT.spinFor(target, vex::degrees);
    }
    void prop(double distance, bool ynHeadingCorrection, int maxSpeed) {
        devices::DT.stop();
        double target = helpers::distance_to_degrees(distance);
        double startHeading = devices::turnyTurn.rotation();
        double position = (devices::leftDT.position(vex::degrees) + devices::rightDT.position(vex::degrees))/2;
        target += position;
        double distanceError = target - position;
        double headingError = startHeading - devices::turnyTurn.rotation();
        double headingCorrection = 0;
        double speed = 0;
        while (fabs(distanceError) > propTolerance) {
            position = (devices::leftDT.position(vex::degrees) + devices::rightDT.position(vex::degrees))/2;
            distanceError = target - position;
            speed = helpers::clamp(propDriveKP * distanceError, -maxSpeed, maxSpeed);
            if (fabs(speed) < propMinSpeed) speed = (speed < 0) ? -propMinSpeed : propMinSpeed;
            headingError = startHeading - devices::turnyTurn.rotation();
            headingCorrection = (ynHeadingCorrection) ? headingError * propHeadingKP : 0;
            devices::leftDT.spin(vex::forward, speed + headingCorrection, vex::percent);
            devices::rightDT.spin(vex::forward, speed + headingCorrection, vex::percent);
            vex::wait(15, vex::msec);
        }
        position = (devices::leftDT.position(vex::degrees) + devices::rightDT.position(vex::degrees))/2;
        distanceError = target - position;
        for (int i = 1; i <= propNumOvercorrections; i++) {
            if (fabs(distanceError) > propTolerance) devices::DT.spinFor(distanceError, vex::degrees);
            vex::wait(10, vex::msec);
        }
        devices::DT.stop();
        vex::wait(50, vex::msec);
    }
    void prop(double distance, int maxSpeed) {
        prop(distance, false, maxSpeed);
    }
}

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

namespace lift {
    void basic(konstants::Direction direction, double inches, double maxUpSpeed, double maxDownSpeed) {

    }
}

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