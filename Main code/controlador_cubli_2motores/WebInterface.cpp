#include "WebInterface.h"
#include <SPIFFS.h>

// Definir las variables externas
extern float angle;
extern float gyro_filt;
extern int pwm1_prev;
extern int pwm2_prev;
extern int motor1_speed;
extern int motor2_speed;
extern float eK1, eK2, eK3, eK4;

// Instancia global
WebInterface webInterface;

// Variables estáticas para las lambdas
static WebServer* serverPtr = nullptr;

WebInterface::WebInterface() : server(80), webSocket(81) {
    serverPtr = &server;
}

void WebInterface::begin() {
    // Inicializar SPIFFS
    if (!SPIFFS.begin(true)) {
        Serial.println("Error montando SPIFFS");
        return;
    }
    
    // Configurar WiFi
    setupWiFi();
    
    // Configurar servidor web
    setupWebServer();
    
    // Configurar WebSocket
    setupWebSocket();
    
    // Cargar ganancias guardadas
    loadGainsFromSPIFFS();
    
    Serial.println("Web Interface inicializada");
}

void WebInterface::setupWiFi() {
    WiFi.softAP(ssid, password);
    IPAddress IP = WiFi.softAPIP();
    Serial.print("AP IP address: ");
    Serial.println(IP);
}

void WebInterface::setupWebServer() {
    // Servir archivos estáticos
    server.on("/", HTTP_GET, []() {
        File file = SPIFFS.open("/index.html", "r");
        if (!file) {
            serverPtr->send(404, "text/plain", "File not found");
            return;
        }
        serverPtr->streamFile(file, "text/html");
        file.close();
    });

    server.on("/styles.css", HTTP_GET, []() {
        File file = SPIFFS.open("/styles.css", "r");
        if (file) {
            serverPtr->streamFile(file, "text/css");
            file.close();
        }
    });

    server.on("/app.js", HTTP_GET, []() {
        File file = SPIFFS.open("/app.js", "r");
        if (file) {
            serverPtr->streamFile(file, "application/javascript");
            file.close();
        }
    });

    // Endpoint para datos en JSON
    server.on("/api/data", HTTP_GET, []() {
        StaticJsonDocument<512> doc;
        doc["angle"] = angle;
        doc["gyro"] = gyro_filt;
        doc["motor1"]["pwm"] = pwm1_prev;
        doc["motor1"]["speed"] = motor1_speed;
        doc["motor2"]["pwm"] = pwm2_prev;
        doc["motor2"]["speed"] = motor2_speed;
        doc["gains"]["k1"] = eK1;
        doc["gains"]["k2"] = eK2;
        doc["gains"]["k3"] = eK3;
        doc["gains"]["k4"] = eK4;
        
        String response;
        serializeJson(doc, response);
        serverPtr->send(200, "application/json", response);
    });

    // Endpoint para establecer ganancias
    server.on("/api/setgains", HTTP_POST, []() {
        if (serverPtr->hasArg("plain")) {
            String body = serverPtr->arg("plain");
            StaticJsonDocument<256> doc;
            DeserializationError error = deserializeJson(doc, body);
            
            if (!error) {
                if (doc.containsKey("k1")) eK1 = doc["k1"];
                if (doc.containsKey("k2")) eK2 = doc["k2"];
                if (doc.containsKey("k3")) eK3 = doc["k3"];
                if (doc.containsKey("k4")) eK4 = doc["k4"];
                
                // Guardar en SPIFFS
                webInterface.saveGainsToSPIFFS();
                
                serverPtr->send(200, "application/json", "{\"status\":\"ok\"}");
            } else {
                serverPtr->send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
            }
        }
    });

    // Control de logging
    server.on("/api/startlog", HTTP_POST, []() {
        webInterface.startLogging();
        serverPtr->send(200, "application/json", "{\"status\":\"logging_started\"}");
    });

    server.on("/api/stoplog", HTTP_POST, []() {
        webInterface.stopLogging();
        serverPtr->send(200, "application/json", "{\"status\":\"logging_stopped\"}");
    });

    server.on("/api/downloadlog", HTTP_GET, []() {
        if (SPIFFS.exists("/balance_log.txt")) {
            File file = SPIFFS.open("/balance_log.txt", "r");
            if (file) {
                serverPtr->streamFile(file, "text/plain");
                file.close();
            }
        } else {
            serverPtr->send(404, "text/plain", "No log file available");
        }
    });

    server.begin();
}

void WebInterface::setupWebSocket() {
    webSocket.begin();
    webSocket.onEvent([this](uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
        this->handleWebSocketEvent(num, type, payload, length);
    });
}

void WebInterface::handleWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
    switch(type) {
        case WStype_DISCONNECTED:
            Serial.printf("[%u] Desconectado!\n", num);
            break;
        case WStype_CONNECTED:
            {
                IPAddress ip = webSocket.remoteIP(num);
                Serial.printf("[%u] Conectado desde %d.%d.%d.%d\n", num, ip[0], ip[1], ip[2], ip[3]);
            }
            break;
        case WStype_TEXT:
            {
                StaticJsonDocument<256> doc;
                DeserializationError error = deserializeJson(doc, payload);
                if (!error) {
                    if (doc.containsKey("setGains")) {
                        JsonObject gains = doc["setGains"];
                        if (gains.containsKey("k1")) eK1 = gains["k1"];
                        if (gains.containsKey("k2")) eK2 = gains["k2"];
                        if (gains.containsKey("k3")) eK3 = gains["k3"];
                        if (gains.containsKey("k4")) eK4 = gains["k4"];
                        saveGainsToSPIFFS();
                    }
                    if (doc.containsKey("startLog")) {
                        startLogging();
                    }
                    if (doc.containsKey("stopLog")) {
                        stopLogging();
                    }
                }
            }
            break;
    }
}

void WebInterface::handleClient() {
    server.handleClient();
    webSocket.loop();
}

void WebInterface::sendDataToClients() {
    StaticJsonDocument<512> doc;
    doc["angle"] = angle;
    doc["gyro"] = gyro_filt;
    doc["motor1"]["pwm"] = pwm1_prev;
    doc["motor1"]["speed"] = motor1_speed;
    doc["motor2"]["pwm"] = pwm2_prev;
    doc["motor2"]["speed"] = motor2_speed;
    doc["gains"]["k1"] = eK1;
    doc["gains"]["k2"] = eK2;
    doc["gains"]["k3"] = eK3;
    doc["gains"]["k4"] = eK4;
    
    String jsonStr;
    serializeJson(doc, jsonStr);
    webSocket.broadcastTXT(jsonStr);
}

void WebInterface::setGains(float k1, float k2, float k3, float k4) {
    eK1 = k1;
    eK2 = k2;
    eK3 = k3;
    eK4 = k4;
    saveGainsToSPIFFS();
}

void WebInterface::getGains(float &k1, float &k2, float &k3, float &k4) {
    k1 = eK1;
    k2 = eK2;
    k3 = eK3;
    k4 = eK4;
}

void WebInterface::startLogging() {
    isLogging = true;
    logStartTime = millis();
    logBuffer = "";
    Serial.println("Logging iniciado");
}

void WebInterface::stopLogging() {
    isLogging = false;
    saveLogToSPIFFS();
    Serial.println("Logging detenido");
}

String WebInterface::getTimestamp() {
    unsigned long ms = millis() - logStartTime;
    unsigned long seconds = ms / 1000;
    unsigned long minutes = seconds / 60;
    unsigned long hours = minutes / 60;
    
    seconds %= 60;
    minutes %= 60;
    ms %= 1000;
    
    char buffer[20];
    sprintf(buffer, "%02lu:%02lu:%02lu.%03lu", hours, minutes, seconds, ms);
    return String(buffer);
}

void WebInterface::addToLog() {
    if (!isLogging) return;
    
    static unsigned long lastLog = 0;
    if (millis() - lastLog > 200) { // 5Hz
        lastLog = millis();
        
        String timestamp = getTimestamp();
        String lineM1 = timestamp + " M1 PWM: " + String(pwm1_prev) + 
                       " | Angle: " + String(angle, 2) + 
                       " | Speed: " + String(motor1_speed);
        String lineM2 = timestamp + " M2 PWM: " + String(pwm2_prev) + 
                       " | Angle: " + String(angle, 2) + 
                       " | Speed: " + String(motor2_speed);
        
        logBuffer += lineM1 + "\n" + lineM2 + "\n";
        
        // Guardar en buffer cada 50 líneas
        static int lineCount = 0;
        lineCount++;
        if (lineCount >= 50) {
            File file = SPIFFS.open("/balance_log.txt", FILE_APPEND);
            if (file) {
                file.print(logBuffer);
                file.close();
                logBuffer = "";
                lineCount = 0;
            }
        }
    }
}

void WebInterface::saveLogToSPIFFS() {
    if (logBuffer.length() > 0) {
        File file = SPIFFS.open("/balance_log.txt", FILE_APPEND);
        if (file) {
            file.print(logBuffer);
            file.close();
            logBuffer = "";
        }
    }
}

void WebInterface::saveGainsToSPIFFS() {
    StaticJsonDocument<256> doc;
    doc["k1"] = eK1;
    doc["k2"] = eK2;
    doc["k3"] = eK3;
    doc["k4"] = eK4;
    
    File file = SPIFFS.open("/gains.json", "w");
    if (file) {
        serializeJson(doc, file);
        file.close();
    }
}

void WebInterface::loadGainsFromSPIFFS() {
    if (SPIFFS.exists("/gains.json")) {
        File file = SPIFFS.open("/gains.json", "r");
        if (file) {
            StaticJsonDocument<256> doc;
            DeserializationError error = deserializeJson(doc, file);
            if (!error) {
                eK1 = doc["k1"] | 200;
                eK2 = doc["k2"] | 50.00;
                eK3 = doc["k3"] | 2.5;
                eK4 = doc["k4"] | 0.014;
                Serial.println("Ganancias cargadas desde SPIFFS");
            }
            file.close();
        }
    }
}
