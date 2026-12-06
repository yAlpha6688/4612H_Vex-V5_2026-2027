#include "vex.h"
#include "helpers.hpp"
#include "auton_drive.hpp"
#include "things.hpp"

namespace drive{
    //functions
    void basic(double distance, int maxSpeed) {
        double target = helpers::distance_to_degrees(distance);
        things::DT.setVelocity(maxSpeed, vex::pct);
        things::DT.spinFor(target, vex::degrees);
    }
    void prop(double distance, bool ynHeadingCorrection, int maxSpeed) {
        things::DT.stop();
        double target = helpers::distance_to_degrees(distance);
        double startHeading = things::turnyTurn.rotation();
        double position = (things::leftDT.position(vex::degrees) + things::rightDT.position(vex::degrees))/2;
        target += position;
        double distanceError = target - position;
        double headingError = startHeading - things::turnyTurn.rotation();
        double headingCorrection = 0;
        double speed = 0;
        while (fabs(distanceError) > propTolerance) {
            position = (things::leftDT.position(vex::degrees) + things::rightDT.position(vex::degrees))/2;
            distanceError = target - position;
            speed = helpers::clamp(propDriveKP * distanceError, -maxSpeed, maxSpeed);
            if (fabs(speed) < propMinSpeed) speed = (speed < 0) ? -propMinSpeed : propMinSpeed;
            headingError = startHeading - things::turnyTurn.rotation();
            headingCorrection = (ynHeadingCorrection) ? headingError * propHeadingKP : 0;
            things::leftDT.spin(vex::forward, speed + headingCorrection, vex::percent);
            things::rightDT.spin(vex::forward, speed + headingCorrection, vex::percent);
            vex::wait(15, vex::msec);
        }
        position = (things::leftDT.position(vex::degrees) + things::rightDT.position(vex::degrees))/2;
        distanceError = target - position;
        for (int i = 1; i <= propNumOvercorrections; i++) {
            if (fabs(distanceError) > propTolerance) things::DT.spinFor(distanceError, vex::degrees);
            vex::wait(10, vex::msec);
        }
        things::DT.stop();
        vex::wait(50, vex::msec);
    }
    void prop(double distance, int maxSpeed) {
        prop(distance, false, maxSpeed);
    }
}