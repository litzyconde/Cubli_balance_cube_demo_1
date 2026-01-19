#ifndef hall_h
#define hall_h

#include "Arduino.h"

#define ENCODER_PPR 100
#define ENCODER_CPR (4 * ENCODER_PPR)

// Máximo número de encoders (Cubli = 3)
#define MAX_HALL 3

class Hall {
public:
    // Constructor: pines A y B del encoder
    Hall(int pin_A, int pin_B);

    // Inicialización
    void init();

    // Actualizar velocidad
    void read();

    // Velocidad angular [rad/s]
    float omega;

private:
    int pin_A;
    int pin_B;

    volatile long count;
    long last_count;
    unsigned long last_time;

    int index;  // índice en la tabla estática

    // Tabla de instancias
    static Hall* instances[MAX_HALL];
    static int instance_count;

    // ISR
    static void IRAM_ATTR isrA();
    static void IRAM_ATTR isrB();

    // Manejo interno
    void handleInterrupt();
};

#endif
