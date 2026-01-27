// Conexión automática a ESP32
const ESP_IP = window.location.hostname;
const ws = new WebSocket(`ws://${ESP_IP}:81`);

// Estado
let isConnected = false;
let isLogging = false;

// Conectar WebSocket
ws.onopen = function() {
    console.log("✅ Conectado a ESP32");
    isConnected = true;
    updateConnectionStatus(true);
    showNotification("Conectado a ESP32", "success");
};

ws.onmessage = function(event) {
    try {
        const data = JSON.parse(event.data);
        updateFromESP32(data);
    } catch (err) {
        console.error("Error parsing data:", err);
    }
};

ws.onclose = function() {
    console.log("❌ Desconectado");
    isConnected = false;
    updateConnectionStatus(false);
    showNotification("Desconectado de ESP32", "warning");
};

// Actualizar datos desde ESP32
function updateFromESP32(data) {
    // Actualizar valores en tiempo real
    document.getElementById('angle-x').textContent = data.angle.toFixed(2);
    document.getElementById('gyro-x').textContent = data.gyro.toFixed(2);
    document.getElementById('motor1-pwm').textContent = data.motor1.pwm;
    document.getElementById('motor1-rpm').textContent = data.motor1.speed;
    document.getElementById('motor2-pwm').textContent = data.motor2.pwm;
    document.getElementById('motor2-rpm').textContent = data.motor2.speed;
    
    // Actualizar ganancias
    if (data.gains) {
        document.getElementById('k1-current').textContent = data.gains.k1;
        document.getElementById('k2-current').textContent = data.gains.k2;
        document.getElementById('k3-current').textContent = data.gains.k3;
        document.getElementById('k4-current').textContent = data.gains.k4;
    }
}

// Función para enviar ganancias
function updateGainsValues() {
    const gains = {
        setGains: {
            k1: parseFloat(document.getElementById('k1-input').value),
            k2: parseFloat(document.getElementById('k2-input').value),
            k3: parseFloat(document.getElementById('k3-input').value),
            k4: parseFloat(document.getElementById('k4-input').value)
        }
    };
    
    if (ws.readyState === WebSocket.OPEN) {
        ws.send(JSON.stringify(gains));
        showNotification("Ganancias enviadas", "success");
    }
}

// Control de logging
function startLogging() {
    if (ws.readyState === WebSocket.OPEN) {
        ws.send(JSON.stringify({startLog: true}));
        isLogging = true;
        updateLogStatus();
        showNotification("Registro iniciado", "success");
    }
}

function stopLogging() {
    if (ws.readyState === WebSocket.OPEN) {
        ws.send(JSON.stringify({stopLog: true}));
        isLogging = false;
        updateLogStatus();
        showNotification("Registro detenido", "info");
    }
}

function downloadLog() {
    window.open(`http://${ESP_IP}/api/downloadlog`, '_blank');
}

// Inicialización
document.addEventListener('DOMContentLoaded', function() {
    // Configurar event listeners
    document.getElementById('update-gains-btn').addEventListener('click', updateGainsValues);
    document.getElementById('start-log-btn').addEventListener('click', startLogging);
    document.getElementById('stop-log-btn').addEventListener('click', stopLogging);
    document.getElementById('download-log-btn').addEventListener('click', downloadLog);
    
    // Intentar conexión automática
    setTimeout(() => {
        if (ws.readyState !== WebSocket.OPEN) {
            ws = new WebSocket(`ws://${ESP_IP}:81`);
        }
    }, 1000);
});