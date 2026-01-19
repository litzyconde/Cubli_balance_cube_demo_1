#include "motor.h"

// Constructor
Motor::Motor(int pin_enable, int pin_pwm)
    : pin_enable(pin_enable), pin_pwm(pin_pwm) {

    pinMode(pin_enable, OUTPUT);

    // Configurar PWM: 1 kHz, 12 bits
    channel = pin_pwm % 8;  // asignación simple de canal
    ledcSetup(channel, 1000, 12);
    ledcAttachPin(pin_pwm, channel);
}

// Inicialización
void Motor::init() {
    // Prueba básica de giro
    set_torque(0.02);
    delay(200);
    set_torque(-0.02);
    delay(200);
    set_torque(0.0);
}

// Mapeo torque → PWM
void Motor::set_torque(float tau) {
    bool enable;
    float duty_norm;

    if (tau == 0.0) {
        enable = false;
        duty_norm = 0.5;  // neutro
    }
    else {
        enable = true;

        // Saturación
        if (tau > tau_max) tau = tau_max;
        if (tau < -tau_max) tau = -tau_max;

        // Mapeo lineal [-tau_max, tau_max] → [0.1, 0.9]
        duty_norm = 0.5 + 0.4 * (tau / tau_max);
    }

    digitalWrite(pin_enable, enable);

    uint32_t duty = duty_norm * 4095;
    ledcWrite(channel, duty);
}
