#include "vex.h"
#include "helpers.hpp"
#include "autons.hpp"

namespace drive{
    //functions
    void basic(double distance) {
        double target = helpers::distance_to_degrees(distance);
        devices::DT.spinFor(target, vex::degrees);
    }
    void prop(double distance, bool ynHeadingCorrection, double maxSpeed) {
        devices::DT.stop();
        double target = helpers::distance_to_degrees(distance);
        double startHeading = devices::turnyTurn.rotation();
        double position = (devices::leftDT.position(vex::degrees) + devices::rightDT.position(vex::degrees))/2;
        target += position;
        double distanceError = target - position;
        double headingError = startHeading - devices::turnyTurn.rotation();
        double headingCorrection = 0;
        double speed = 0;
        while (fabs(distanceError) > drive::tolerance) {
            position = (devices::leftDT.position(vex::degrees) + devices::rightDT.position(vex::degrees))/2;
            speed = helpers::clamp(driveKP * distanceError, -maxSpeed, maxSpeed);
            if (fabs(speed) < minSpeed) speed = (speed < 0) ? -minSpeed : minSpeed;
            headingError = startHeading - devices::turnyTurn.rotation();
            headingCorrection = (ynHeadingCorrection) ? headingError * headingKP : 0;
            devices::leftDT.spin(vex::forward, speed + headingCorrection, vex::percent);
            devices::rightDT.spin(vex::forward, speed + headingCorrection, vex::percent);
            vex::wait(15, vex::msec);
        }
    }
}