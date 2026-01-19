#include "mpu6050.h"

// Constructor
MPU6050::MPU6050(int pin_sda, int pin_scl)
    : pin_sda(pin_sda), pin_scl(pin_scl) {
}

// Initialize MPU6050
void MPU6050::init() {
    Wire.begin(pin_sda, pin_scl);
    Wire.setClock(400000);

    // Wake up MPU6050
    writeRegister(0x6B, 0x00);
    delay(100);

    // Accelerometer: ±2 g
    writeRegister(0x1C, 0x00);

    // Gyroscope: ±250 °/s
    writeRegister(0x1B, 0x00);
}

// Read sensor data
void MPU6050::read() {
    uint8_t buffer[14];
    readRegisters(0x3B, buffer, 14);

    // Raw accelerometer
    int16_t ax_raw = (buffer[0] << 8) | buffer[1];
    int16_t ay_raw = (buffer[2] << 8) | buffer[3];
    int16_t az_raw = (buffer[4] << 8) | buffer[5];

    // Raw gyroscope
    int16_t gx_raw = (buffer[8] << 8) | buffer[9];
    int16_t gy_raw = (buffer[10] << 8) | buffer[11];
    int16_t gz_raw = (buffer[12] << 8) | buffer[13];

    // Accelerometer [g] with calibration
    ax = f_acc * (ax_raw / 16384.0f - b_acc_x);
    ay = f_acc * (ay_raw / 16384.0f - b_acc_y);
    az = f_acc * (az_raw / 16384.0f - b_acc_z);

    // Gyroscope [rad/s] with calibration
    gx = (gx_raw / 131.0f - b_gyr_x) * DEG_TO_RAD;
    gy = (gy_raw / 131.0f - b_gyr_y) * DEG_TO_RAD;
    gz = (gz_raw / 131.0f - b_gyr_z) * DEG_TO_RAD;
}

// Write single register
void MPU6050::writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

// Read multiple registers
void MPU6050::readRegisters(uint8_t reg, uint8_t* buffer, uint8_t length) {
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU6050_ADDR, length);

    for (uint8_t i = 0; i < length; i++) {
        buffer[i] = Wire.read();
    }
}
