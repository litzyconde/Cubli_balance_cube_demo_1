#ifndef WEB_INTERFACE_H
#define WEB_INTERFACE_H

#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>
#include <SPIFFS.h>
#include <driver/ledc.h> 

// Declaraciones externas de tus variables
extern float angle;
extern float gyro_filt;
extern int pwm1_prev;
extern int pwm2_prev;
extern int motor1_speed;
extern int motor2_speed;
extern float eK1, eK2, eK3, eK4;

class WebInterface {
private:
    // Servidores
    WebServer server;
    WebSocketsServer webSocket;
    
    // Configuración WiFi
    const char* ssid = "ESP32-Balance";
    const char* password = "12345678";
    
    // Variables de log
    bool isLogging = false;
    unsigned long logStartTime = 0;
    String logBuffer;
    
    // Métodos privados
    void setupWiFi();
    void setupWebServer();
    void setupWebSocket();
    void handleWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length);
    
    String getTimestamp();
    void saveLogToSPIFFS();
    void saveGainsToSPIFFS();
    void loadGainsFromSPIFFS();
    
public:
    // Constructor
    WebInterface();
    
    // Inicialización
    void begin();
    
    // Bucle principal
    void handleClient();
    
    // Métodos para enviar datos
    void sendDataToClients();
    
    // Métodos públicos para logging
    void addToLog();
    
    // Getters/Setters
    void setGains(float k1, float k2, float k3, float k4);
    void getGains(float &k1, float &k2, float &k3, float &k4);
    
    // Control de logging
    void startLogging();
    void stopLogging();
    bool isLoggingActive() { return isLogging; }
};

extern WebInterface webInterface;

#endif
