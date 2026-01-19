#ifndef parameters_h
#define parameters_h

// =======================================================
// SYSTEM TIMING
// =======================================================
const float f = 250.0f;                 // Control frequency [Hz]
const float dt = 1.0f / f;              // Sampling period [s]
const unsigned int dt_us = dt * 1e6;     // Sampling period [µs]

// =======================================================
// IMU CALIBRATION (MPU6050 - measured offline)
// =======================================================

// Gyroscope bias [rad/s]
const float b_gyr_x = -1.546817;
const float b_gyr_y = 2.715053;
const float b_gyr_z = -0.900756;

// Accelerometer bias [g]
const float b_acc_x = -0.041106;
const float b_acc_y = -0.010137;
const float b_acc_z = 0.084599;

// Accelerometer scale factor
const float f_acc = 1.085425;

// =======================================================
// PHYSICAL CONSTANTS
// =======================================================
const float pi = 3.14159265359f;
const float g = 9.80665f;

// =======================================================
// STRUCTURE PARAMETERS (Cubli)
// =======================================================
const float l = 0.15f;        //  side length [m] (≈ 15 cm)
const float m_s = 0.46972f;        // Structure mass [kg]
const float I_s_xx = 1.46e-3f;     // Structure inertia [kg·m²]
// =======================================================
// REACTION WHEEL PARAMETERS (NIDEC)
// =======================================================
const float m_w = 0.14278f;        // Wheel + rotor mass [kg]

const float I_w_xx = 2.33e-4f;     // Axial inertia [kg·m²]
const float I_w_yy = 1.40e-4f;     // Transversal inertia [kg·m²]

// =======================================================
// COMBINED CUBLI PARAMETERS
// =======================================================
const float m_c = m_s + 3.0f * m_w;

const float I_c_xx_bar =
I_s_xx
+ 2.0f * I_w_yy
+ (m_s + 2.0f * m_w) * l * l / 2.0f;

const float I_c_xy_bar =
-(m_s + m_w) * l * l / 4.0f;

const float m_c_bar = m_c - m_w;
const float m_c_bar_g_l = m_c_bar * g * l;

// =======================================================
// MOTOR / ACTUATION (PWM APPROXIMATION)
// =======================================================
const float tau_max = 0.04f;    // Max motor torque [Nm] (NIDEC)

// Friction model (initial estimates)
const float tau_c = 1.0e-3f;    // Coulomb friction [Nm]
const float bw = 5.0e-6f;    // Viscous friction [Nms/rad]

// =======================================================
// ESTIMATOR GAINS
// =======================================================
const float lds = 1.0f;     // Attitude estimator gain
const float ldw = 150.0f;   // Wheel estimator gain

// =======================================================
// CONTROLLER GAINS (to be tuned experimentally)
// =======================================================
const float kp = 300.0f;
const float kd = 40.0f;
const float kpw = 0.009f;
const float kdw = 0.02f;

// =======================================================
// INITIAL ORIENTATION (Cubli on vertex)
// =======================================================
const float phi_e = 0.0f;

const float qu0 = cos(phi_e / 2.0f + acos(sqrt(3.0f) / 3.0f) / 2.0f);
const float qu1 = sqrt(2.0f) / 2.0f * sin(phi_e / 2.0f + acos(sqrt(3.0f) / 3.0f) / 2.0f);
const float qu2 = -sqrt(2.0f) / 2.0f * sin(phi_e / 2.0f + acos(sqrt(3.0f) / 3.0f) / 2.0f);
const float qu3 = 0.0f;

// Precomputed quaternion terms
const float qu0_qu0 = qu0 * qu0;
const float qu0_qu1 = qu0 * qu1;
const float qu0_qu2 = qu0 * qu2;
const float qu0_qu3 = qu0 * qu3;
const float qu1_qu1 = qu1 * qu1;
const float qu1_qu2 = qu1 * qu2;
const float qu1_qu3 = qu1 * qu3;
const float qu2_qu2 = qu2 * qu2;
const float qu2_qu3 = qu2 * qu3;
const float qu3_qu3 = qu3 * qu3;

// =======================================================
// SAFETY LIMITS
// =======================================================
const float phi_min = 5.0f * pi / 180.0f;
const float phi_max = 40.0f * pi / 180.0f;

// =======================================================
// TRAJECTORY PARAMETERS (minimum jerk)
// =======================================================
const float pos_traj = 2.0f * pi;
const float t_rest = 10.0f;
const float t_traj = 20.0f;

const float cra_0 = 720.0f * pos_traj / pow(t_traj, 5);
const float sna_0 = 360.0f * pos_traj / pow(t_traj, 4);
const float jer_0 = 60.0f * pos_traj / pow(t_traj, 3);

#endif
