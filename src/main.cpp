// header files
#include <algorithm>
#include <cmath>
#include "globals.hpp" // shared hardware declarations; definitions are in globals.cpp
#include "AutonSelector.hpp" // selector interface; implementation is in AutonSelector.cpp
#include "Autonomous_Paths.hpp" // route declarations; implementations are in Autonomous_Paths.cpp

// creates autonSelector object
AutonSelector autonSelector;

void on_center_button() {}	

void initialize() {
    pros::screen::erase();
    pros::screen::print(pros::E_TEXT_MEDIUM, 20, 70, "Lesson 8 - checking devices");
    pros::delay(500);
    if (driveInstalled() && IMU.is_installed()) {
        pros::screen::print(pros::E_TEXT_MEDIUM, 20, 110, "Calibrating IMU - keep still");
        chassis.calibrate();
        odometryReady = !IMU.is_calibrating() && std::isfinite(IMU.get_heading());
    }
    pros::screen::erase();
    pros::delay(1000);
    /*
    Sets up the autons and passes in the all the routes as a vector (similar to an array)
    Each autonomousRoute contains the team color, name, description, and the acutal path
    */
    autonSelector.setAutons(std::vector<autonomousRoute>{
        //autonomousRoute{"color", "name", "description", path from Autonomous_Paths.hpp},
        autonomousRoute{"red", "Red Auton 1", "1st Red Auton", redAuton1},
        autonomousRoute{"red", "Red Auton 2", "2nd Red Auton", redAuton2},
        autonomousRoute{"blue", "Blue Auton 1", "1st Blue Auton", blueAuton1},
        autonomousRoute{"blue", "Blue Auton 2", "2nd Blue Auton", blueAuton2}
    });
    autonSelector.setSkillsAuton(autonomousRoute{"red", "Skills", "Skills Auton", exampleAuton});
    // Starts the auton selector screen (NOT the actual auton yet)
    autonSelector.start();

    // ===================================================================
    // =========== Put standard initialization code below here ===========
    // ===================================================================
}

void disabled() {}
   
void competition_initialize() {}

void autonomous() {
    // Code to run during the autonomous period
    if (odometryReady && driveInstalled() && IMU.is_installed()) autonSelector.runAuton();
}

static int readStick(pros::controller_analog_e_t axis) {
    const int value = master.get_analog(axis);
    if (value == PROS_ERR || (value >= -5 && value <= 5)) return 0;
    return value;
}

void opcontrol() {
    while (true) {
        // Lesson 5 controls: left stick for speed, right stick for steering.
        if (controllerConnected(master.is_connected()) && !pros::competition::is_disabled() && driveInstalled()) {
            const int power = readStick(pros::E_CONTROLLER_ANALOG_LEFT_Y);
            const int turn = readStick(pros::E_CONTROLLER_ANALOG_RIGHT_X);
            leftDT.move(std::clamp(power + turn, -127, 127));
            rightDT.move(std::clamp(power - turn, -127, 127));
        } else {
            leftDT.move(0);
            rightDT.move(0);
        }
        pros::delay(20);
    }
}
