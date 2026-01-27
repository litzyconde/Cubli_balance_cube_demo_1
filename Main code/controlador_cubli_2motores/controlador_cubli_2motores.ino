#include <Wire.h>
#include "WebInterface.h"
#include <Arduino.h>

// ===== TU PINOUT EXACTO ===== 
#define M1_ENABLE   19
#define M2_ENABLE   25
#define BUZZER      23
#define INT_LED     2

// ----- MOTOR 1 -----
#define DIR1        5
#define ENC1_1      16
#define ENC1_2      17
#define PWM1        18
#define PWM1_CH     0  // Cambiar a 0 o 1

// ----- MOTOR 2 -----
#define DIR2        32
#define ENC2_1      34
#define ENC2_2      35
#define PWM2        33
#define PWM2_CH     1  // Cambiar a 0 o 1

#define SDA_PIN     21
#define SCL_PIN     22
#define MPU6050     0x68

#define BASE_FREQ   20000
#define TIMER_BIT   8

// ===== CONTROL PARAMETERS =====
float eK1 = 200;
float eK2 = 50.00;
float eK3 = 2.5;
float eK4 = 0.014;

float alpha = 0.9;
float angle = 0;
float gyro = 0;
float gyro_filt = 0;
float motor1_pos = 0;
float motor2_pos = 0;
float angle_offset = 50.9;

int16_t GyX, GyY, GyZ, AcX, AcY, AcZ;
int16_t gyro_offset = 0;

volatile int enc_count1 = 0;
volatile int enc_count2 = 0;
int motor1_speed = 0;
int motor2_speed = 0;

unsigned long lastMicros = 0;

int pwm1_prev = 0;
int pwm2_prev = 0;

// =================================================
void setup() {
  Serial.begin(115200);

  // Inicializar Web Interface en otro núcleo
  xTaskCreatePinnedToCore(
    webInterfaceTask,
    "WebInterface",
    15000,
    NULL,
    1,
    NULL,
    1
  );

  // ---- TU SETUP ORIGINAL ----
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(400000);

  pinMode(M1_ENABLE, OUTPUT);
  pinMode(M2_ENABLE, OUTPUT);
  digitalWrite(M1_ENABLE, HIGH);
  digitalWrite(M2_ENABLE, HIGH);

  pinMode(DIR1, OUTPUT);
  pinMode(DIR2, OUTPUT);
  pinMode(INT_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(ENC1_1), ENC1_READ, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC1_2), ENC1_READ, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC2_1), ENC2_READ, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC2_2), ENC2_READ, CHANGE);

  // CONFIGURACIÓN PWM CORREGIDA (usa el mismo método que en tu código original)
  ledcSetup(PWM1_CH, BASE_FREQ, TIMER_BIT);
  ledcAttachPin(PWM1, PWM1_CH);
  ledcSetup(PWM2_CH, BASE_FREQ, TIMER_BIT);
  ledcAttachPin(PWM2, PWM2_CH);

  iniciarMPU();
  calibrarGyro();

  lastMicros = micros();
}

// =================================================
void loop() {
  // ---- TU LOOP ORIGINAL EXACTO ----
  unsigned long now = micros();
  float dt = (now - lastMicros) / 1000000.0;
  lastMicros = now;

  leerMPU();
  gyro = (GyX - gyro_offset) / 131.0;
  float accAngle = atan2(AcY, -AcZ) * 57.2958;
  angle = 0.996 * (angle + gyro * dt) + 0.004 * accAngle;
  gyro_filt = alpha * gyro + (1 - alpha) * gyro_filt;

  motor1_speed = enc_count1;
  motor2_speed = enc_count2;
  enc_count1 = 0;
  enc_count2 = 0;

  float error = angle - angle_offset;

  if (abs(error) > 6) {
    Motor1_control(0);
    Motor2_control(0);
    pwm1_prev = 0;
    pwm2_prev = 0;
    return;
  }

  int pwm1 = eK1 * error +
             eK2 * gyro_filt +
             eK3 * motor1_speed +
             eK4 * motor1_pos;

  int pwm2 = eK1 * error +
             eK2 * gyro_filt +
             eK3 * motor2_speed +
             eK4 * motor2_pos;

  pwm1 = constrain(pwm1, -141, 141);
  pwm2 = constrain(pwm2, -141, 141);

  int delta1 = pwm1 - pwm1_prev;
  int delta2 = pwm2 - pwm2_prev;
  delta1 = constrain(delta1, -12, 12);
  delta2 = constrain(delta2, -12, 12);
  pwm1 = pwm1_prev + delta1;
  pwm2 = pwm2_prev + delta2;
  pwm1_prev = pwm1;
  pwm2_prev = pwm2;

  motor1_pos += motor1_speed / 5.0;
  motor2_pos += motor2_speed / 5.0;

  Motor1_control(pwm1);
  Motor2_control(pwm2);

  if (abs(error) < 0.3) {
    Motor1_control(0);
    Motor2_control(0);
    pwm1_prev = 0;
    pwm2_prev = 0;
    return;
  }

  static unsigned long t = 0;
  if (millis() - t > 150) {
    t = millis();
    Serial.print("Error: ");
    Serial.print(error);
    Serial.print(" | PWM1: ");
    Serial.print(pwm1);
    Serial.print(" | PWM2: ");
    Serial.println(pwm2);
  }
}

// =================================================
void webInterfaceTask(void * parameter) {
  webInterface.begin();
  
  unsigned long lastSend = 0;
  
  for(;;) {
    webInterface.handleClient();
    
    if (millis() - lastSend > 100) {
      lastSend = millis();
      webInterface.sendDataToClients();
      webInterface.addToLog();
    }
    
    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

// =================================================
void Motor1_control(int sp) {
  if (sp < 0) {
    digitalWrite(DIR1, LOW);
  } else {
    digitalWrite(DIR1, HIGH);
  }
  
  // Usar ledcWrite con el canal PWM1_CH
  ledcWrite(PWM1_CH, abs(sp));  // Escribir al canal
}

void Motor2_control(int sp) {
  if (sp < 0) {
    digitalWrite(DIR2, LOW);
  } else {
    digitalWrite(DIR2, HIGH);
  }
  
  // Usar ledcWrite con el canal PWM2_CH
  ledcWrite(PWM2_CH, abs(sp));  // Escribir al canal
}
// =================================================
// TUS FUNCIONES ORIGINALES (iguales)
void iniciarMPU() {
  Wire.beginTransmission(MPU6050);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();
}

void leerMPU() {
  Wire.beginTransmission(MPU6050);
  Wire.write(0x43);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050, 6, true);
  GyX = Wire.read() << 8 | Wire.read();

  Wire.beginTransmission(MPU6050);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050, 6, true);
  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();
}

void calibrarGyro() {
  long sum = 0;
  for (int i = 0; i < 600; i++) {
    leerMPU();
    sum += GyX;
    delay(2);
  }
  gyro_offset = sum / 600;
}

void ENC1_READ() {
  static int state = 0;
  state = (state << 2 | (digitalRead(ENC1_1) << 1) | digitalRead(ENC1_2)) & 0x0f;
  if (state == 0x02 || state == 0x0d || state == 0x04 || state == 0x0b)
    enc_count1++;
  else if (state == 0x01 || state == 0x0e || state == 0x08 || state == 0x07)
    enc_count1--;
}

void ENC2_READ() {
  static int state = 0;
  state = (state << 2 | (digitalRead(ENC2_1) << 1) | digitalRead(ENC2_2)) & 0x0f;
  if (state == 0x02 || state == 0x0d || state == 0x04 || state == 0x0b)
    enc_count2++;
  else if (state == 0x01 || state == 0x0e || state == 0x08 || state == 0x07)
    enc_count2--;
}
