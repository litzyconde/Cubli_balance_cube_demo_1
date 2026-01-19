#ifndef estimator_attitude_h
#define estimator_attitude_h

#include "Arduino.h"

#include "../definitions/parameters.h"
#include "../classes/mpu6050.h"   // ← CAMBIO: IMU correcta

// Attitude estimator class
class AttitudeEstimator {
    public:
        // Constructor
        AttitudeEstimator(int pin_sda, int pin_scl);

        // Initializer
        void init();

        // Estimate step
        void estimate();

        // Rotation quaternion estimations
        float q0, q1, q2, q3;

        // Angular velocity (rad/s) estimations
        float omega_x, omega_y, omega_z;

        // Raw IMU access (ya en unidades físicas)
        float ax(), ay(), az();
        float gx(), gy(), gz();

    private:
        // IMU sensor object
        MPU6050 imu;

        // Predict step
        void predict(float omega_x, float omega_y, float omega_z);

        // Correct step
        void correct(float ax, float ay, float az);

        // Angular velocity bias (rad/s) — cargado desde parameters.h
        float b_omega_x, b_omega_y, b_omega_z;
};

#endif
