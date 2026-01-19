// =======================================================
// CONFIGURATION
// =======================================================
#define OTA 0
#define USE_NONLINEAR_CONTROLLER 1

#include <TickTwo.h>

// =======================================================
// CUBE CONTROLLER LIBRARY
// =======================================================
#include "src/cube-controller.h"

// =======================================================
// OBJECT INSTANTIATION
// =======================================================

// Motors (ENABLE, PWM)
Motor motor1(M1_ENABLE, M1_PWM);
Motor motor2(M2_ENABLE, M2_PWM);
Motor motor3(M3_ENABLE, M3_PWM);

// Wheel estimators (ENC_A, ENC_B)
WheelEstimator whe_est_1(M1_ENC_A, M1_ENC_B);
WheelEstimator whe_est_2(M2_ENC_A, M2_ENC_B);
WheelEstimator whe_est_3(M3_ENC_A, M3_ENC_B);

// Attitude estimator (MPU6050)
AttitudeEstimator att_est(IMU_SDA, IMU_SCL);

// Controller and trajectory
AttitudeWheelController cont(USE_NONLINEAR_CONTROLLER);
AttitudeTrajectory att_tra;

// =======================================================
// TIMERS
// =======================================================
void controller();
TickTwo timer(controller, dt_us, 0, MICROS_MICROS);

void control_led();
TickTwo timer_led(control_led, 200, 0, MILLIS);

// =======================================================
// STATE VARIABLES
// =======================================================
float qe0, qe1, qe2, qe3;
float phi;
float phi_lim = phi_min;

bool flag_tra = false;
bool flag_arm = false;
bool flag_terminate = false;
bool led_status = false;

float tau_1 = 0.0f, tau_2 = 0.0f, tau_3 = 0.0f;

// =======================================================
// SETUP
// =======================================================
void setup() {
    Serial.begin(921600);
    Serial.println("Cubli controller - ESP32 (NIDEC + MPU6050)");

    delay(1000);

    // Motor initialization
    motor1.init();
    motor2.init();
    motor3.init();

    // Wheel estimator initialization
    whe_est_1.init();
    whe_est_2.init();
    whe_est_3.init();

    // Attitude estimator initialization
    att_est.init();

    // Start timers
    timer.start();
    timer_led.start();
}

// =======================================================
// LOOP
// =======================================================
void loop() {
    timer.update();
    timer_led.update();
}

// =======================================================
// CONTROLLER CALLBACK (250 Hz)
// =======================================================
void controller() {
    // Wheel state estimation
    whe_est_1.estimate(tau_1);
    whe_est_2.estimate(tau_2);
    whe_est_3.estimate(tau_3);

    // Attitude estimation
    att_est.estimate();

    // Quaternion error
    qe0 = att_est.q0 * att_tra.qr0 + att_est.q1 * att_tra.qr1 +
          att_est.q2 * att_tra.qr2 + att_est.q3 * att_tra.qr3;
    qe1 = att_est.q0 * att_tra.qr1 - att_est.q1 * att_tra.qr0 -
          att_est.q2 * att_tra.qr3 + att_est.q3 * att_tra.qr2;
    qe2 = att_est.q0 * att_tra.qr2 - att_est.q2 * att_tra.qr0 +
          att_est.q1 * att_tra.qr3 - att_est.q3 * att_tra.qr1;
    qe3 = att_est.q0 * att_tra.qr3 - att_est.q1 * att_tra.qr2 +
          att_est.q2 * att_tra.qr1 - att_est.q3 * att_tra.qr0;

    qe0 /= sqrt(qe0 * qe0 + qe1 * qe1 + qe2 * qe2 + qe3 * qe3);
    phi = 2.0f * acos(qe0);

    if (abs(phi) <= phi_lim && !flag_terminate) {
        flag_arm = true;
        phi_lim = phi_max;

        if (!flag_tra) {
            flag_tra = true;
            att_tra.init();
        }
        att_tra.generate();

        cont.control(
            att_tra.qr0, att_tra.qr1, att_tra.qr2, att_tra.qr3,
            att_est.q0, att_est.q1, att_est.q2, att_est.q3,
            att_tra.omega_r_x, att_tra.omega_r_y, att_tra.omega_r_z,
            att_est.omega_x, att_est.omega_y, att_est.omega_z,
            att_tra.alpha_r_x, att_tra.alpha_r_y, att_tra.alpha_r_z,
            whe_est_1.theta_w, whe_est_2.theta_w, whe_est_3.theta_w,
            whe_est_1.omega_w, whe_est_2.omega_w, whe_est_3.omega_w
        );

        tau_1 = cont.tau_1;
        tau_2 = cont.tau_2;
        tau_3 = cont.tau_3;
    } else {
        tau_1 = tau_2 = tau_3 = 0.0f;
        if (flag_arm) {
            flag_arm = false;
            flag_terminate = true;
        }
    }

    motor1.set_torque(tau_1);
    motor2.set_torque(tau_2);
    motor3.set_torque(tau_3);
}

// =======================================================
// LED STATUS
// =======================================================
void control_led() {
    if (flag_arm) {
        if (abs(phi) <= phi_lim - 10.0f * pi / 180.0f) {
            neopixelWrite(RGB_BUILTIN, 0, 255, 0);
        } else {
            neopixelWrite(RGB_BUILTIN,
                          led_status ? 255 : 0,
                          led_status ? 0   : 255,
                          0);
            led_status = !led_status;
        }
    } else {
        neopixelWrite(RGB_BUILTIN, 255, 0, 0);
    }
}
