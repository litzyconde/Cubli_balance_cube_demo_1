#ifndef estimator_wheel_h
#define estimator_wheel_h

#include "Arduino.h"

#include "../definitions/parameters.h"
#include "../classes/hall.h"

// Wheel estimator class
class WheelEstimator {
public:
    // Constructor: encoder AB
    WheelEstimator(int pin_A, int pin_B);

    // Initializer
    void init();

    // Estimate step
    void estimate(float tau = 0.0);

    // Angular displacement (rad), velocity (rad/s) and acceleration (rad/s^2)
    float theta_w;
    float omega_w;
    float omega_w_dot;

    // Get encoder angular velocity directly
    float omega();

private:
    // Encoder object (AB)
    Hall hall;

    // Predict step
    void predict(float tau);

    // Correct step
    void correct(float omega_w_m);
};

#endif
