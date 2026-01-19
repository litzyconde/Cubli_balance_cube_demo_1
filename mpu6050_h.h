#ifndef mpu6050_h
#define mpu6050_h

#include "Arduino.h"
#include <Wire.h>

#include "../definitions/parameters.h"

// MPU6050 I2C address
#define MPU6050_ADDR 0x68

class MPU6050 {
public:
    // Constructor
    MPU6050(int pin_sda, int pin_scl);

    // Initialize sensor
    void init();

    // Read sensor data
    void read();

    // Accelerometer data [g]
    float ax, ay, az;

    // Gyroscope data [rad/s]
    float gx, gy, gz;

private:
    int pin_sda, pin_scl;

    // Low-level I2C helpers
    void writeRegister(uint8_t reg, uint8_t value);
    void readRegisters(uint8_t reg, uint8_t* buffer, uint8_t length);
};

#endif
