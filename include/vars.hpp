#include "vex.h"

namespace devices {
    namespace drive {
        //dt motors - all green cartridges
        vex::motor driveMotorL1 = vex::motor(vex::PORT2, vex::ratio18_1, true);
        vex::motor driveMotorL2 = vex::motor(vex::PORT1, vex::ratio18_1, false);
        vex::motor driveMotorR1 = vex::motor(vex::PORT10, vex::ratio18_1, false);
        vex::motor driveMotorR2 = vex::motor(vex::PORT9, vex::ratio18_1, true);

        //dt motor groups
        vex::motor_group leftDT(driveMotorL1, driveMotorL2);
        vex::motor_group rightDT(driveMotorR1, driveMotorR2);
        vex::motor_group fullDT(driveMotorL1, driveMotorL1, driveMotorR1, driveMotorR2);

        //inertial sensor
        vex::inertial turnyTurn = vex::inertial(vex::PORT8, vex::right);
    }
    namespace tools {
        //controller
        vex::controller clickyClick = vex::controller();

        //lift motors - both green cartridges
        vex::motor liftMotorL1 = vex::motor(vex::PORT7, vex::ratio18_1, true   );
        vex::motor liftMotorR1 = vex::motor(vex::PORT6, vex::ratio18_1, false  );

        //lift motor group
        vex::motor_group liftyLift(liftMotorL1,   liftMotorR1);

        //claw - no cartridge
        vex::motor grabbyGrab = vex::motor(vex::PORT20, false);

        //claw intake - no cartridge
        vex::motor suckySuck1 = vex::motor(vex::PORT11, false);
    }
}
namespace konstants {
    namespace drive {
        //dt values
        constexpr vex::brakeType driveStopMode = coast;
        constexpr vex::brakeType autonStopMode = hold;
        constexpr double autonSpeed = 50;

        //wheel values
        constexpr double pi = 3.14159265358979;
        constexpr double wheelDiameter = 3.25; //inches
        constexpr double gearRatio = 1.0; // motor turns per ONE wheel turn
    }
    namespace tools {
        //lift values
        constexpr double liftUpSpeed = 30;
        constexpr double liftDownSpeed = 30;
        constexpr double liftRatio = 1.0;    // motor turns per lift gear turn

        //intake values
        constexpr double suckSpeed = 80;

        //claw values
        constexpr double grabSpeed = 80;
    }
    namespace tuning{
        namespace driveProp {
            //PID konstants
            constexpr double driveKP = 0.35;
            constexpr double headingKP = 1.5;

            //other values
            constexpr double minSpeed = 8;
            constexpr double tolerance = 5;
        }

        constexpr double stickDeadband = 5;
    }
}
namespace changings {
    namespace drive {
        //speed
        bool fastMode = false;
        double driveFactor = 1;
        double turnFactor = 1;

        //controller
        double fwrd = 0;
        double turn = 0;
    }
    namespace tools {
        //currently pressed bools
        bool yPressed = false;
        bool upPressed = false;
        bool downPressed = false;

        //was pressed bools
        bool yWasPressed = false;
        bool upWasPressed = false;
        bool downWasPressed = false;
    }
}