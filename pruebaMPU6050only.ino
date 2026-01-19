#include <Wire.h>

#define MPU6050_ADDR 0x68
#define ACCEL_CONFIG 0x1C
#define GYRO_CONFIG  0x1B
#define PWR_MGMT_1   0x6B

int16_t AcX, AcY, AcZ;
int16_t GyX, GyY, GyZ;

float AccAngleX, AccAngleY;
float GyroAngleX = 0, GyroAngleY = 0;
float angleX = 0, angleY = 0;

float gyroScale = 131.0;
float alpha = 0.98;
unsigned long prevTime = 0;

void writeTo(byte reg, byte value) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission(true);
}

void setup_MPU() {
  writeTo(PWR_MGMT_1, 0x00);
  writeTo(ACCEL_CONFIG, 0x00);
  writeTo(GYRO_CONFIG, 0x00);
  delay(100);
}

void setup() {
  Serial.begin(115200);
  Wire.begin();

  Serial.println("Iniciando MPU6050...");
  setup_MPU();
  Serial.println("MPU6050 listo.\n");
}

void leer_MPU() {

  // Leer gyro
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x43);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MPU6050_ADDR, (uint8_t)6);

  GyX = Wire.read() << 8 | Wire.read();
  GyY = Wire.read() << 8 | Wire.read();
  GyZ = Wire.read() << 8 | Wire.read();

  // Leer accel
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MPU6050_ADDR, (uint8_t)6);

  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();
}

void loop() {

  leer_MPU();

  unsigned long currTime = millis();
  float dt = (currTime - prevTime) / 1000.0;
  prevTime = currTime;

  AccAngleX = atan2(AcY, AcZ) * 57.2958;
  AccAngleY = atan2(AcX, AcZ) * 57.2958;

  angleX = alpha * (angleX + (GyX / gyroScale) * dt) + (1 - alpha) * AccAngleX;
  angleY = alpha * (angleY + (GyY / gyroScale) * dt) + (1 - alpha) * AccAngleY;

  Serial.print("AX=");
  Serial.print(AcX);
  Serial.print(" AY=");
  Serial.print(AcY);
  Serial.print(" AZ=");
  Serial.print(AcZ);

  Serial.print(" | GX=");
  Serial.print(GyX);
  Serial.print(" GY=");
  Serial.print(GyY);
  Serial.print(" GZ=");
  Serial.print(GyZ);

  Serial.print(" | AngleX=");
  Serial.print(angleX);
  Serial.print(" AngleY=");
  Serial.println(angleY);

  delay(100);
}
