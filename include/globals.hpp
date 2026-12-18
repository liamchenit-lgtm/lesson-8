#ifndef GLOBALS_HPP
#define GLOBALS_HPP

#include "main.h"
#include "lemlib/api.hpp"
#include <string>

// Declarations only: the shared objects are defined once in globals.cpp.
extern std::string autonomousPath;
extern std::string teamColor;
extern pros::Controller master;
extern pros::Controller slave;
extern pros::MotorGroup leftDT;
extern pros::MotorGroup rightDT;
extern pros::Imu IMU;
extern lemlib::Drivetrain drivetrain;
extern lemlib::OdomSensors sensors;
extern lemlib::ControllerSettings lateral_controller;
extern lemlib::ControllerSettings angular_controller;
extern lemlib::Chassis chassis;
extern bool odometryReady;
bool driveInstalled();

// The V5 kernel returns a connection status, and PROS_ERR on read failure.
inline bool controllerConnected(int status) {
    return status > 0 && status != PROS_ERR;
}

// Constants
constexpr double PI = 3.141592;


// provides a cleaner way to access controller buttons
namespace buttons {
    constexpr auto R1 = pros::E_CONTROLLER_DIGITAL_R1;
    constexpr auto R2 = pros::E_CONTROLLER_DIGITAL_R2;
    constexpr auto L1 = pros::E_CONTROLLER_DIGITAL_L1;
    constexpr auto L2 = pros::E_CONTROLLER_DIGITAL_L2;
    constexpr auto A = pros::E_CONTROLLER_DIGITAL_A;
    constexpr auto B = pros::E_CONTROLLER_DIGITAL_B;
    constexpr auto Y = pros::E_CONTROLLER_DIGITAL_Y;
    constexpr auto X = pros::E_CONTROLLER_DIGITAL_X;
    constexpr auto UP = pros::E_CONTROLLER_DIGITAL_UP;
    constexpr auto DOWN = pros::E_CONTROLLER_DIGITAL_DOWN;
    constexpr auto LEFT = pros::E_CONTROLLER_DIGITAL_LEFT;
    constexpr auto RIGHT = pros::E_CONTROLLER_DIGITAL_RIGHT;
}

// provides a cleaner way to access motor brake modes
const pros::motor_brake_mode_e_t brake = pros::E_MOTOR_BRAKE_BRAKE; // quickly stops the motor but does not hold position
const pros::motor_brake_mode_e_t coast = pros::E_MOTOR_BRAKE_COAST; // spins freely when stopped
const pros::motor_brake_mode_e_t hold = pros::E_MOTOR_BRAKE_HOLD;   // holds the motor in place when stopped

#endif
