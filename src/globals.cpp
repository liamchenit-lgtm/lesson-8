#include "globals.hpp"

/*
//================================ LemLib Library ==================================
- LemLibs is a library that provides improved autonomous and opControl for VEX V5 robots.
- It works with PROS and offers detalied documentation: https://lemlib.readthedocs.io/en/stable/about.html

//================== Installation Instructions =================
1) To begin, open the "Integrated Terminal" in the PROS extension and run the command:
    a) pros c add-depot LemLib https://raw.githubusercontent.com/LemLib/LemLib/depot/stable.json
        - This will install the LemLib library
        - This command only needs to be run once per machine
    b) pros c apply LemLib
        - This line actually applies LemLibs to your project
        - Run this command every time you create a new project
    c) To update LemLib, run:
        - pros c update LemLib
2) Finally, include the library in your code by adding:
    - #include "lemlib/api.hpp"

//================== Configuring LemLibs ==================
- The first thing we need to do is configure the basic drivetrain and sensors
- This is unique to every robot's size, motors, and ports
- There are many parameters that can be configured
    - Most can be left as default
- The following code is an example of how to configure the drivetrain and sensors
*/

std::string autonomousPath = "none";
std::string teamColor = "none";
pros::Controller master(pros::E_CONTROLLER_MASTER);
pros::Controller slave(pros::E_CONTROLLER_PARTNER);

//==============================================================================================================
//====================================== Start of LemLibs Configuration ========================================
//==============================================================================================================

/*-------------Define all configurations-------------*/
// Standard motor definitions, include the port and gearset
/*
Red Gearset: 100 RPM
Green Gearset: 200 RPM
Blue Gearset: 600 RPM
*/
// Lesson 5 local drivetrain (src/src/main.cpp). A negative motor port reverses that motor.
constexpr int LEFT_WHEELS_PORT = 20;
constexpr int RIGHT_WHEELS_PORT = -10;
constexpr int IMU_PORT = 11;

pros::MotorGroup leftDT({LEFT_WHEELS_PORT}, pros::v5::MotorGears::green);
pros::MotorGroup rightDT({RIGHT_WHEELS_PORT}, pros::v5::MotorGears::green);
pros::Imu IMU(IMU_PORT);


/* ================== Chassis Configuration ==================
- Before we define the chassis, we need to define the wheel diameter and track width
- The track width is the distance between the middle of the left and right wheels
- Wheel diameter is the diameter of the wheels in inches
    - LemLibs has a set of constants for common wheel sizes
- Horizontal drift is a more advanced feature that allows   further tuning during autonomous
    - The default value of 2 is good for now
*/

// Drivetrain Settings
lemlib::Drivetrain drivetrain(&leftDT,                      // left motor group
                              &rightDT,                     // right motor group
                              11.75,                           // Track Width
                              lemlib::Omniwheel::NEW_4,     // Wheel Diameter
                              200,                          // Drivetrain rpm
                              2                             // Horizontal Drift (default 2)
);


/* ================== Odometry Configuration ==================
- odometry is a way to track the position of the robot using sensors
- for the robot's heading (direction it is facing):
    - IMU is best
- for the robot's vertical position:
    - a vertical tracking wheel is best
    - the built in motor encoder is less ideal
- for the robot's horizontal position:
    - a horizontal tracking wheel is best
    - if not possible, at least use traction wheels to avoid slipping
- The most ideal setup is to have 1 imu, 1 vertical tracking wheel, and 1 horizontal tracking wheel

Tracking Wheels
    - These are iNDEPENTANT freely spinning wheels that are used to track the position of the robot
    - A optical shaft sensor or rotation sensor can be used for ths purpose
    - Tracking wheels are usually found under the robot and not on the drivetrain

- For now, we will not use any tracking wheels
- How to define the odometry sensors is shown below
*/

// Odometry Settings
lemlib::OdomSensors sensors(nullptr,    // vertical tracking wheel 1
                            nullptr,    // vertical tracking wheel 2
                            nullptr,    // horizontal tracking wheel 1
                            nullptr,    // horizontal tracking wheel 2,
                            &IMU        // inertial sensor
);



/* ================== PID Configuration ==================
- The lateral controller adjusts forward or backward motion based on distance error.
- The angular controller adjusts turning based on heading error.
- Both use sensor feedback to adjust motor power as the robot moves.
- Start with the settings below. Tuning depends on the robot.
*/
// Lateral PID Controller
lemlib::ControllerSettings lateral_controller(10,   // proportional gain (kP)
                                              0,    // integral gain (kI)
                                              3,     // derivative gain (kD)
                                              3,    // anti windup
                                              1,    // small error range, in inches
                                              100,  // small error range timeout, in milliseconds
                                              3,    // large error range, in inches
                                              500,  // large error range timeout, in milliseconds
                                              20    // maximum acceleration (slew)
);

// Angular PID Controller
lemlib::ControllerSettings angular_controller(2,    // proportional gain (kP)
                                              0,    // integral gain (kI)
                                              10,   // derivative gain (kD)
                                              3,    // anti windup
                                              1,    // small error range, in degrees
                                              100,  // small error range timeout, in milliseconds
                                              3,    // large error range, in degrees
                                              500,  // large error range timeout, in milliseconds
                                              0     // maximum acceleration (slew)
);

// Finally, create the hassis
lemlib::Chassis chassis(drivetrain, // drivetrain settings
                        lateral_controller, // lateral PID settings
                        angular_controller, // angular PID settings
                        sensors // odometry sensors
);

bool odometryReady = false;

bool driveInstalled() {
    return pros::Device::get_plugged_type(std::abs(LEFT_WHEELS_PORT)) == pros::DeviceType::motor &&
           pros::Device::get_plugged_type(std::abs(RIGHT_WHEELS_PORT)) == pros::DeviceType::motor;
}
