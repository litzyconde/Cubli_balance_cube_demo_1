#ifndef cube_controller_h
#define cube_controller_h

// =======================================================
// DEFINITIONS
// =======================================================
#include "definitions/parameters.h"
#include "definitions/pins.h"

// =======================================================
// HARDWARE DRIVERS
// =======================================================
#include "classes/hall.h"        // Encoder AB
#include "classes/mpu6050.h"     // IMU MPU6050 (I2C low-level)
#include "classes/motor.h"       // PWM-controlled motor

// =======================================================
// ESTIMATION MODULES
// =======================================================
#include "classes/estimator_wheel.h"
#include "classes/estimator_attitude.h"

// =======================================================
// CONTROL MODULES
// =======================================================
#include "classes/controller_attitude_wheel.h"
#include "classes/trajectory_attitude.h"

#endif
