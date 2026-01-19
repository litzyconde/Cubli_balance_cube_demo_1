#include "hall.h"

// Inicialización de estáticos
Hall* Hall::instances[MAX_HALL] = { nullptr };
int Hall::instance_count = 0;

// Constructor
Hall::Hall(int pin_A, int pin_B)
    : pin_A(pin_A), pin_B(pin_B),
    count(0), last_count(0), omega(0.0) {

    // Registrar instancia
    index = instance_count;
    instances[index] = this;
    instance_count++;
}

// Inicialización
void Hall::init() {
    pinMode(pin_A, INPUT_PULLUP);
    pinMode(pin_B, INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(pin_A), isrA, CHANGE);
    attachInterrupt(digitalPinToInterrupt(pin_B), isrB, CHANGE);

    last_time = micros();
}

// ISR canal A
void IRAM_ATTR Hall::isrA() {
    for (int i = 0; i < instance_count; i++) {
        instances[i]->handleInterrupt();
    }
}

// ISR canal B
void IRAM_ATTR Hall::isrB() {
    for (int i = 0; i < instance_count; i++) {
        instances[i]->handleInterrupt();
    }
}

// Manejo interno de interrupción
void Hall::handleInterrupt() {
    bool A = digitalRead(pin_A);
    bool B = digitalRead(pin_B);

    if (A == B) {
        count++;
    }
    else {
        count--;
    }
}

// Cálculo de velocidad
void Hall::read() {
    unsigned long now = micros();
    unsigned long dt_us = now - last_time;

    if (dt_us == 0) return;

    long delta = count - last_count;

    omega = (2.0 * PI * delta) / (ENCODER_CPR * (dt_us * 1e-6));

    last_count = count;
    last_time = now;
}
