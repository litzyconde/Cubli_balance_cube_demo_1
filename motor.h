#ifndef motor_h
#define motor_h

#include "Arduino.h"
#include "../definitions/parameters.h"

// Motor class (PWM-controlled, no current control)
class Motor {
public:
    // Constructor: enable pin + PWM pin
    Motor(int pin_enable, int pin_pwm);

    // Initialize motor
    void init();

    // Set torque reference (Nm)
    void set_torque(float tau);

private:
    // PWM channel
    int channel;

    // Pins
    int pin_enable;
    int pin_pwm;
};

#endif
