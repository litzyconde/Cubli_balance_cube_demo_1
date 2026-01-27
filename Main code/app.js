// Datos iniciales (simulando el JSON)
let deviceData = {
    motor1: {
        rpm: 0,
        pwm: 0
    },
    motor2: {
        rpm: 0,
        pwm: 0
    },
    angleX: {
        angle: 0.0,
        gyro: 0.0
    },
    angleY: {
        angle: 0.0,
        gyro: 0.0
    },
    balance: {
        status: "INACTIVO",
        mode: "NONE"
    },
    connection: {
        status: "NO CONECTADO",
        dataPoints: 0
    },
    mpu6050: {
        x: 0.0,
        y: 0.0,
        z: 0.0
    },
    acceleration: {
        x: 0.0,
        y: 0.0,
        z: 9.8  // Valor inicial para gravedad
    },
    gyroscope: {
        x: 0.0,
        y: 0.0,
        z: 0.0
    },
    gains: {
        k1: 2.5,
        k2: 0.5,
        k3: 1.2,
        k4: 0.8
    }
};

// Estado de la aplicación
let isConnected = false;
let isBalancing = false;
let isLogging = false;
let dataInterval;
let logInterval;

// Variables para gráficas
let timeLabels = [];
let timeCounter = 0;
let maxDataPoints = 40;
let rpmChart, pwmChart, angleChart, accelChart, gyroChart;

// Variables para registro de datos
let logData = [];
let logStartTime = null;

// Referencias a elementos DOM
const connectBtn = document.getElementById('connect-btn');
const balanceBtn = document.getElementById('balance-btn');
const updateGainsBtn = document.getElementById('update-gains-btn');
const clearChartsBtn = document.getElementById('clear-charts-btn');
const connectionDot = document.getElementById('connection-dot');
const connectionStatus = document.getElementById('connection-status');
const balanceStatus = document.getElementById('balance-status');

// Referencias a elementos de registro
const startLogBtn = document.getElementById('start-log-btn');
const stopLogBtn = document.getElementById('stop-log-btn');
const downloadLogBtn = document.getElementById('download-log-btn');
const clearLogBtn = document.getElementById('clear-log-btn');
const logStatusElement = document.getElementById('log-status');
const logLinesElement = document.getElementById('log-lines');
const logSizeElement = document.getElementById('log-size');
const logPreviewElement = document.getElementById('log-preview');
const logCountElement = document.getElementById('log-count');

// Referencias a inputs de ganancias
const k1Input = document.getElementById('k1-input');
const k2Input = document.getElementById('k2-input');
const k3Input = document.getElementById('k3-input');
const k4Input = document.getElementById('k4-input');
const k1Current = document.getElementById('k1-current');
const k2Current = document.getElementById('k2-current');
const k3Current = document.getElementById('k3-current');
const k4Current = document.getElementById('k4-current');

// Función para formatear tiempo con milisegundos
function formatTimeWithMillis(date) {
    const hours = date.getHours().toString().padStart(2, '0');
    const minutes = date.getMinutes().toString().padStart(2, '0');
    const seconds = date.getSeconds().toString().padStart(2, '0');
    const milliseconds = date.getMilliseconds().toString().padStart(3, '0');
    return `${hours}:${minutes}:${seconds}.${milliseconds}`;
}

// Función para agregar una entrada al registro
function addLogEntry() {
    if (!isLogging || !isBalancing) return;
    
    const now = new Date();
    const timestamp = formatTimeWithMillis(now);
    
    // Crear entrada para motor 1
    const entryM1 = {
        timestamp,
        motor: 'M1',
        pwm: deviceData.motor1.pwm,
        angle: deviceData.angleX.angle.toFixed(2),
        speed: deviceData.motor1.rpm
    };
    
    // Crear entrada para motor 2
    const entryM2 = {
        timestamp,
        motor: 'M2',
        pwm: deviceData.motor2.pwm,
        angle: deviceData.angleY.angle.toFixed(2),
        speed: deviceData.motor2.rpm
    };
    
    // Formatear línea como se solicita
    const lineM1 = `${timestamp} ${entryM1.motor} PWM: ${entryM1.pwm} | Angle: ${entryM1.angle} | Speed: ${entryM1.speed}`;
    const lineM2 = `${timestamp} ${entryM2.motor} PWM: ${entryM2.pwm} | Angle: ${entryM2.angle} | Speed: ${entryM2.speed}`;
    
    // Agregar al array de logs
    logData.push(lineM1);
    logData.push(lineM2);
    
    // Actualizar vista previa (mantener solo las últimas 10 líneas)
    updateLogPreview();
    
    // Actualizar estadísticas
    updateLogStats();
}

// Función para actualizar la vista previa del log
function updateLogPreview() {
    const previewLines = 10;
    const startIndex = Math.max(0, logData.length - previewLines);
    const recentLogs = logData.slice(startIndex);
    
    logPreviewElement.innerHTML = '';
    
    if (recentLogs.length === 0) {
        logPreviewElement.innerHTML = '<div class="log-empty">No hay datos registrados</div>';
        return;
    }
    
    recentLogs.forEach(line => {
        const entryDiv = document.createElement('div');
        entryDiv.className = 'log-entry';
        entryDiv.textContent = line;
        logPreviewElement.appendChild(entryDiv);
    });
    
    // Auto-scroll al final
    logPreviewElement.scrollTop = logPreviewElement.scrollHeight;
}

// Función para actualizar estadísticas del log
function updateLogStats() {
    logLinesElement.textContent = logData.length;
    logCountElement.innerHTML = `${logData.length}<span class="data-unit"> líneas</span>`;
    
    // Calcular tamaño aproximado en KB
    const totalChars = logData.join('\n').length;
    const sizeKB = (totalChars / 1024).toFixed(2);
    logSizeElement.textContent = `${sizeKB} KB`;
}

// Función para iniciar el registro
function startLogging() {
    if (!isConnected || !isBalancing) {
        showNotification("Debe estar conectado y en modo balance para iniciar registro", "warning");
        return;
    }
    
    isLogging = true;
    logStartTime = new Date();
    logStatusElement.textContent = "ACTIVO";
    logStatusElement.style.color = "#06d6a0";
    
    startLogBtn.disabled = true;
    stopLogBtn.disabled = false;
    downloadLogBtn.disabled = true; // Solo habilitar cuando se detenga
    
    // Iniciar intervalo de registro (cada 2 segundos para simular)
    logInterval = setInterval(addLogEntry, 2000);
    
    showNotification("Registro de datos iniciado", "success");
}

// Función para detener el registro
function stopLogging() {
    isLogging = false;
    logStatusElement.textContent = "DETENIDO";
    logStatusElement.style.color = "#ef476f";
    
    startLogBtn.disabled = false;
    stopLogBtn.disabled = true;
    downloadLogBtn.disabled = false;
    
    if (logInterval) {
        clearInterval(logInterval);
    }
    
    // Agregar línea de separación al final del log
    if (logData.length > 0) {
        const stopTime = new Date();
        const duration = Math.round((stopTime - logStartTime) / 1000);
        logData.push(`=== Registro finalizado. Duración: ${duration} segundos. Total: ${logData.length} líneas ===`);
        updateLogPreview();
        updateLogStats();
    }
    
    showNotification("Registro de datos detenido", "info");
}

// Función para descargar el log como archivo TXT
function downloadLog() {
    if (logData.length === 0) {
        showNotification("No hay datos para descargar", "warning");
        return;
    }
    
    // Crear contenido del archivo
    const header = `Registro de datos de balance - ${new Date().toLocaleString()}\n`;
    const separator = "=".repeat(60) + "\n";
    const gainsInfo = `Ganancias aplicadas: K1=${deviceData.gains.k1}, K2=${deviceData.gains.k2}, K3=${deviceData.gains.k3}, K4=${deviceData.gains.k4}\n`;
    const content = header + separator + gainsInfo + separator + logData.join('\n');
    
    // Crear blob y enlace de descarga
    const blob = new Blob([content], { type: 'text/plain' });
    const url = URL.createObjectURL(blob);
    
    const a = document.createElement('a');
    a.href = url;
    a.download = `balance_log_${new Date().toISOString().slice(0, 19).replace(/[:T]/g, '_')}.txt`;
    document.body.appendChild(a);
    a.click();
    
    // Limpiar
    setTimeout(() => {
        document.body.removeChild(a);
        URL.revokeObjectURL(url);
    }, 100);
    
    showNotification(`Log descargado: ${logData.length} líneas`, "success");
}

// Función para limpiar el log
function clearLog() {
    if (logData.length > 0) {
        if (confirm(`¿Está seguro de eliminar ${logData.length} líneas del registro?`)) {
            logData = [];
            updateLogPreview();
            updateLogStats();
            logStatusElement.textContent = "INACTIVO";
            logStatusElement.style.color = "#a5a5a5";
            showNotification("Registro limpiado", "info");
        }
    } else {
        showNotification("El registro ya está vacío", "info");
    }
}

// Inicializar gráficas
function initializeCharts() {
    // Configuración común para gráficas
    const chartOptions = {
        responsive: true,
        maintainAspectRatio: false,
        animation: {
            duration: 0 // Sin animación para mejor rendimiento en tiempo real
        },
        scales: {
            x: {
                grid: {
                    color: 'rgba(255, 255, 255, 0.1)'
                },
                ticks: {
                    color: '#a5a5a5',
                    maxTicksLimit: 8,
                    callback: function(value) {
                        // Mostrar solo segundos
                        return value + 's';
                    }
                },
                title: {
                    display: true,
                    text: 'Tiempo (s)',
                    color: '#a5a5a5'
                }
            },
            y: {
                grid: {
                    color: 'rgba(255, 255, 255, 0.1)'
                },
                ticks: {
                    color: '#a5a5a5'
                }
            }
        },
        plugins: {
            legend: {
                labels: {
                    color: '#e6e6e6',
                    font: {
                        size: 12
                    }
                }
            }
        }
    };

    // Gráfica de RPM
    const rpmCtx = document.getElementById('rpm-chart').getContext('2d');
    rpmChart = new Chart(rpmCtx, {
        type: 'line',
        data: {
            labels: timeLabels,
            datasets: [
                {
                    label: 'Motor 1',
                    data: [],
                    borderColor: '#4361ee',
                    backgroundColor: 'rgba(67, 97, 238, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: true,
                    pointRadius: 0
                },
                {
                    label: 'Motor 2',
                    data: [],
                    borderColor: '#f72585',
                    backgroundColor: 'rgba(247, 37, 133, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: true,
                    pointRadius: 0
                }
            ]
        },
        options: {
            ...chartOptions,
            scales: {
                ...chartOptions.scales,
                y: {
                    ...chartOptions.scales.y,
                    title: {
                        display: true,
                        text: 'RPM',
                        color: '#a5a5a5'
                    }
                }
            }
        }
    });

    // Gráfica de PWM
    const pwmCtx = document.getElementById('pwm-chart').getContext('2d');
    pwmChart = new Chart(pwmCtx, {
        type: 'line',
        data: {
            labels: timeLabels,
            datasets: [
                {
                    label: 'Motor 1',
                    data: [],
                    borderColor: '#4cc9f0',
                    backgroundColor: 'rgba(76, 201, 240, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                },
                {
                    label: 'Motor 2',
                    data: [],
                    borderColor: '#7209b7',
                    backgroundColor: 'rgba(114, 9, 183, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                }
            ]
        },
        options: {
            ...chartOptions,
            scales: {
                ...chartOptions.scales,
                y: {
                    ...chartOptions.scales.y,
                    title: {
                        display: true,
                        text: 'PWM',
                        color: '#a5a5a5'
                    }
                }
            }
        }
    });

    // Gráfica de ángulo MPU6050
    const angleCtx = document.getElementById('angle-chart').getContext('2d');
    angleChart = new Chart(angleCtx, {
        type: 'line',
        data: {
            labels: timeLabels,
            datasets: [
                {
                    label: 'Eje X',
                    data: [],
                    borderColor: '#ff9e00',
                    backgroundColor: 'rgba(255, 158, 0, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                },
                {
                    label: 'Eje Y',
                    data: [],
                    borderColor: '#4dff88',
                    backgroundColor: 'rgba(77, 255, 136, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                },
                {
                    label: 'Eje Z',
                    data: [],
                    borderColor: '#ff4d6d',
                    backgroundColor: 'rgba(255, 77, 109, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                }
            ]
        },
        options: {
            ...chartOptions,
            scales: {
                ...chartOptions.scales,
                y: {
                    ...chartOptions.scales.y,
                    title: {
                        display: true,
                        text: 'Ángulo (°)',
                        color: '#a5a5a5'
                    }
                }
            }
        }
    });

    // Gráfica de aceleración MPU6050
    const accelCtx = document.getElementById('accel-chart').getContext('2d');
    accelChart = new Chart(accelCtx, {
        type: 'line',
        data: {
            labels: timeLabels,
            datasets: [
                {
                    label: 'Acel X',
                    data: [],
                    borderColor: '#ff6b6b',
                    backgroundColor: 'rgba(255, 107, 107, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                },
                {
                    label: 'Acel Y',
                    data: [],
                    borderColor: '#5dffb4',
                    backgroundColor: 'rgba(93, 255, 180, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                },
                {
                    label: 'Acel Z',
                    data: [],
                    borderColor: '#9d4edd',
                    backgroundColor: 'rgba(157, 78, 221, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                }
            ]
        },
        options: {
            ...chartOptions,
            scales: {
                ...chartOptions.scales,
                y: {
                    ...chartOptions.scales.y,
                    title: {
                        display: true,
                        text: 'Aceleración (g)',
                        color: '#a5a5a5'
                    }
                }
            }
        }
    });

    // Gráfica de giroscopio
    const gyroCtx = document.getElementById('gyro-chart').getContext('2d');
    gyroChart = new Chart(gyroCtx, {
        type: 'line',
        data: {
            labels: timeLabels,
            datasets: [
                {
                    label: 'Gyro X',
                    data: [],
                    borderColor: '#ffd166',
                    backgroundColor: 'rgba(255, 209, 102, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                },
                {
                    label: 'Gyro Y',
                    data: [],
                    borderColor: '#06d6a0',
                    backgroundColor: 'rgba(6, 214, 160, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                },
                {
                    label: 'Gyro Z',
                    data: [],
                    borderColor: '#118ab2',
                    backgroundColor: 'rgba(17, 138, 178, 0.1)',
                    borderWidth: 3,
                    tension: 0.2,
                    fill: false,
                    pointRadius: 0
                }
            ]
        },
        options: {
            ...chartOptions,
            scales: {
                ...chartOptions.scales,
                y: {
                    ...chartOptions.scales.y,
                    title: {
                        display: true,
                        text: 'Velocidad (°/s)',
                        color: '#a5a5a5'
                    }
                }
            }
        }
    });
}

// Actualizar gráficas con nuevos datos
function updateCharts() {
    // Incrementar contador de tiempo (segundos)
    timeCounter++;
    
    // Agregar nueva etiqueta de tiempo (solo segundos)
    timeLabels.push(timeCounter.toString());
    
    // Limitar el número de puntos en las gráficas
    if (timeLabels.length > maxDataPoints) {
        timeLabels.shift();
        
        // Remover el primer dato de cada dataset
        rpmChart.data.datasets.forEach(dataset => {
            dataset.data.shift();
        });
        
        pwmChart.data.datasets.forEach(dataset => {
            dataset.data.shift();
        });
        
        angleChart.data.datasets.forEach(dataset => {
            dataset.data.shift();
        });
        
        accelChart.data.datasets.forEach(dataset => {
            dataset.data.shift();
        });
        
        gyroChart.data.datasets.forEach(dataset => {
            dataset.data.shift();
        });
    }
    
    // Actualizar etiquetas de tiempo
    rpmChart.data.labels = timeLabels;
    pwmChart.data.labels = timeLabels;
    angleChart.data.labels = timeLabels;
    accelChart.data.labels = timeLabels;
    gyroChart.data.labels = timeLabels;
    
    // Agregar nuevos datos a las gráficas
    rpmChart.data.datasets[0].data.push(deviceData.motor1.rpm);
    rpmChart.data.datasets[1].data.push(deviceData.motor2.rpm);
    
    pwmChart.data.datasets[0].data.push(deviceData.motor1.pwm);
    pwmChart.data.datasets[1].data.push(deviceData.motor2.pwm);
    
    angleChart.data.datasets[0].data.push(deviceData.mpu6050.x);
    angleChart.data.datasets[1].data.push(deviceData.mpu6050.y);
    angleChart.data.datasets[2].data.push(deviceData.mpu6050.z);
    
    accelChart.data.datasets[0].data.push(deviceData.acceleration.x);
    accelChart.data.datasets[1].data.push(deviceData.acceleration.y);
    accelChart.data.datasets[2].data.push(deviceData.acceleration.z);
    
    gyroChart.data.datasets[0].data.push(deviceData.gyroscope.x);
    gyroChart.data.datasets[1].data.push(deviceData.gyroscope.y);
    gyroChart.data.datasets[2].data.push(deviceData.gyroscope.z);
    
    // Actualizar gráficas
    rpmChart.update('none');
    pwmChart.update('none');
    angleChart.update('none');
    accelChart.update('none');
    gyroChart.update('none');
}

// Limpiar gráficas
function clearCharts() {
    timeLabels = [];
    timeCounter = 0;
    
    // Limpiar datos de todas las gráficas
    rpmChart.data.labels = [];
    rpmChart.data.datasets.forEach(dataset => {
        dataset.data = [];
    });
    
    pwmChart.data.labels = [];
    pwmChart.data.datasets.forEach(dataset => {
        dataset.data = [];
    });
    
    angleChart.data.labels = [];
    angleChart.data.datasets.forEach(dataset => {
        dataset.data = [];
    });
    
    accelChart.data.labels = [];
    accelChart.data.datasets.forEach(dataset => {
        dataset.data = [];
    });
    
    gyroChart.data.labels = [];
    gyroChart.data.datasets.forEach(dataset => {
        dataset.data = [];
    });
    
    // Actualizar gráficas
    rpmChart.update();
    pwmChart.update();
    angleChart.update();
    accelChart.update();
    gyroChart.update();
    
    showNotification("Gráficas limpiadas", "info");
}

// Función para actualizar la interfaz con los datos
function updateUI(data) {
    // Motor 1
    document.getElementById('motor1-rpm').innerHTML = `${data.motor1.rpm}<span class="data-unit">RPM</span>`;
    document.getElementById('motor1-pwm').textContent = data.motor1.pwm;
    
    // Motor 2
    document.getElementById('motor2-rpm').innerHTML = `${data.motor2.rpm}<span class="data-unit">RPM</span>`;
    document.getElementById('motor2-pwm').textContent = data.motor2.pwm;
    
    // Ángulo X
    document.getElementById('angle-x').innerHTML = `${data.angleX.angle.toFixed(1)}<span class="data-unit">°</span>`;
    document.getElementById('gyro-x').innerHTML = `${data.angleX.gyro.toFixed(1)}<span class="data-unit">°/s</span>`;
    
    // Ángulo Y
    document.getElementById('angle-y').innerHTML = `${data.angleY.angle.toFixed(1)}<span class="data-unit">°</span>`;
    document.getElementById('gyro-y').innerHTML = `${data.angleY.gyro.toFixed(1)}<span class="data-unit">°/s</span>`;
    
    // Estado Balance
    document.getElementById('balance-mode').textContent = data.balance.mode;
    
    // Conexión
    document.getElementById('data-points').innerHTML = `${data.connection.dataPoints}<span class="data-unit"> puntos</span>`;
    
    // Posición MPU6050
    document.getElementById('axis-x').innerHTML = `${data.mpu6050.x.toFixed(1)}<span class="data-unit">°</span>`;
    document.getElementById('axis-y').innerHTML = `${data.mpu6050.y.toFixed(1)}<span class="data-unit">°</span>`;
    document.getElementById('axis-z').innerHTML = `${data.mpu6050.z.toFixed(1)}<span class="data-unit">°</span>`;
    
    // Aceleración
    document.getElementById('accel-x').innerHTML = `${data.acceleration.x.toFixed(2)}<span class="data-unit">g</span>`;
    document.getElementById('accel-y').innerHTML = `${data.acceleration.y.toFixed(2)}<span class="data-unit">g</span>`;
    document.getElementById('accel-z').innerHTML = `${data.acceleration.z.toFixed(2)}<span class="data-unit">g</span>`;
    
    // Giroscopio
    document.getElementById('gyro-x-value').innerHTML = `${data.gyroscope.x.toFixed(1)}<span class="data-unit">°/s</span>`;
    document.getElementById('gyro-y-value').innerHTML = `${data.gyroscope.y.toFixed(1)}<span class="data-unit">°/s</span>`;
    document.getElementById('gyro-z-value').innerHTML = `${data.gyroscope.z.toFixed(1)}<span class="data-unit">°/s</span>`;
    
    // Estadísticas de gráficas
    document.getElementById('chart-motor1-rpm').textContent = `${data.motor1.rpm} RPM`;
    document.getElementById('chart-motor2-rpm').textContent = `${data.motor2.rpm} RPM`;
    document.getElementById('chart-motor1-pwm').textContent = data.motor1.pwm;
    document.getElementById('chart-motor2-pwm').textContent = data.motor2.pwm;
    
    // Actualizar valores de ganancias actuales
    k1Current.textContent = data.gains.k1;
    k2Current.textContent = data.gains.k2;
    k3Current.textContent = data.gains.k3;
    k4Current.textContent = data.gains.k4;
    
    // Actualizar estado de los botones de registro
    if (isConnected && isBalancing) {
        startLogBtn.disabled = isLogging;
        stopLogBtn.disabled = !isLogging;
    } else {
        startLogBtn.disabled = true;
        stopLogBtn.disabled = true;
    }
    
    // Actualizar estado de conexión
    if (isConnected) {
        connectionDot.classList.remove('disconnected');
        connectionDot.classList.add('connected');
        connectionStatus.textContent = "CONECTADO";
        connectionStatus.classList.remove('status-disconnected');
        connectionStatus.classList.add('status-connected');
        connectBtn.innerHTML = '<i class="fas fa-plug"></i> Desconectar Dispositivo';
        balanceBtn.disabled = false;
        updateGainsBtn.disabled = false;
    } else {
        connectionDot.classList.remove('connected');
        connectionDot.classList.add('disconnected');
        connectionStatus.textContent = "NO CONECTADO";
        connectionStatus.classList.remove('status-connected');
        connectionStatus.classList.add('status-disconnected');
        connectBtn.innerHTML = '<i class="fas fa-plug"></i> Conectar Dispositivo';
        balanceBtn.disabled = true;
        updateGainsBtn.disabled = true;
    }
    
    // Actualizar estado de balance
    if (isBalancing) {
        balanceStatus.textContent = "ACTIVO";
        balanceStatus.classList.remove('status-inactive');
        balanceStatus.classList.add('status-active');
        balanceBtn.innerHTML = '<i class="fas fa-stop"></i> Desactivar Balance';
    } else {
        balanceStatus.textContent = "INACTIVO";
        balanceStatus.classList.remove('status-active');
        balanceStatus.classList.add('status-inactive');
        balanceBtn.innerHTML = '<i class="fas fa-play"></i> Activar Balance';
    }
}

// Función para generar datos simulados
function generateSimulatedData() {
    // Incrementar puntos de datos
    deviceData.connection.dataPoints++;
    
    // Si está conectado y en balance, generar datos activos
    if (isConnected && isBalancing) {
        // Motores: valores aleatorios pero realistas (influenciados por ganancias)
        const gainFactor = deviceData.gains.k1 + deviceData.gains.k2 + deviceData.gains.k3 + deviceData.gains.k4;
        const baseRpm = 50 + gainFactor * 5;
        
        deviceData.motor1.rpm = Math.floor(Math.random() * 80) + baseRpm;
        deviceData.motor2.rpm = Math.floor(Math.random() * 80) + baseRpm;
        deviceData.motor1.pwm = Math.floor(Math.random() * 80) + 20;
        deviceData.motor2.pwm = Math.floor(Math.random() * 80) + 20;
        
        // Ángulos: valores cercanos a cero (simulando balance)
        // Mejor balance con valores de ganancia más altos
        const stability = 4 / (deviceData.gains.k1 + 1);
        deviceData.angleX.angle = (Math.random() - 0.5) * stability;
        deviceData.angleY.angle = (Math.random() - 0.5) * stability;
        deviceData.angleX.gyro = (Math.random() - 0.5) * stability * 2;
        deviceData.angleY.gyro = (Math.random() - 0.5) * stability * 2;
        
        // MPU6050: valores de orientación
        deviceData.mpu6050.x = (Math.random() - 0.5) * 15;
        deviceData.mpu6050.y = (Math.random() - 0.5) * 15;
        deviceData.mpu6050.z = (Math.random() - 0.5) * 15;
        
        // Aceleración: valores realistas para movimiento
        deviceData.acceleration.x = (Math.random() - 0.5) * 0.5;
        deviceData.acceleration.y = (Math.random() - 0.5) * 0.5;
        deviceData.acceleration.z = 9.8 + (Math.random() - 0.5) * 0.2; // Gravedad + variación
        
        // Giroscopio: valores de velocidad angular
        deviceData.gyroscope.x = (Math.random() - 0.5) * 10;
        deviceData.gyroscope.y = (Math.random() - 0.5) * 10;
        deviceData.gyroscope.z = (Math.random() - 0.5) * 5;
        
        // Modo de balance
        deviceData.balance.mode = "AUTO";
    } else if (isConnected && !isBalancing) {
        // Conectado pero sin balance - valores bajos
        deviceData.motor1.rpm = 0;
        deviceData.motor2.rpm = 0;
        deviceData.motor1.pwm = 0;
        deviceData.motor2.pwm = 0;
        deviceData.angleX.angle = 0.0;
        deviceData.angleY.angle = 0.0;
        deviceData.angleX.gyro = 0.0;
        deviceData.angleY.gyro = 0.0;
        deviceData.mpu6050.x = 0.0;
        deviceData.mpu6050.y = 0.0;
        deviceData.mpu6050.z = 0.0;
        deviceData.acceleration.x = 0.0;
        deviceData.acceleration.y = 0.0;
        deviceData.acceleration.z = 9.8;
        deviceData.gyroscope.x = 0.0;
        deviceData.gyroscope.y = 0.0;
        deviceData.gyroscope.z = 0.0;
        deviceData.balance.mode = "STANDBY";
    } else {
        // No conectado - valores en cero
        deviceData.motor1.rpm = 0;
        deviceData.motor2.rpm = 0;
        deviceData.motor1.pwm = 0;
        deviceData.motor2.pwm = 0;
        deviceData.angleX.angle = 0.0;
        deviceData.angleY.angle = 0.0;
        deviceData.angleX.gyro = 0.0;
        deviceData.angleY.gyro = 0.0;
        deviceData.balance.mode = "NONE";
        deviceData.mpu6050.x = 0.0;
        deviceData.mpu6050.y = 0.0;
        deviceData.mpu6050.z = 0.0;
        deviceData.acceleration.x = 0.0;
        deviceData.acceleration.y = 0.0;
        deviceData.acceleration.z = 9.8;
        deviceData.gyroscope.x = 0.0;
        deviceData.gyroscope.y = 0.0;
        deviceData.gyroscope.z = 0.0;
    }
    
    // Actualizar la interfaz
    updateUI(deviceData);
    
    // Actualizar gráficas si está conectado
    if (isConnected) {
        updateCharts();
    }
    
    // Simular el JSON que se recibiría del dispositivo
    const simulatedJson = JSON.stringify(deviceData, null, 2);
    console.log("Datos simulados (JSON):", simulatedJson);
}

// Función para actualizar valores de ganancias
function updateGainsValues() {
    // Obtener valores de los inputs
    const newK1 = parseFloat(k1Input.value);
    const newK2 = parseFloat(k2Input.value);
    const newK3 = parseFloat(k3Input.value);
    const newK4 = parseFloat(k4Input.value);
    
    // Validar valores (ahora sin límites fijos)
    if (isNaN(newK1)) {
        showNotification("K1 debe ser un número válido", "warning");
        k1Input.value = deviceData.gains.k1;
        return;
    }
    
    if (isNaN(newK2)) {
        showNotification("K2 debe ser un número válido", "warning");
        k2Input.value = deviceData.gains.k2;
        return;
    }
    
    if (isNaN(newK3)) {
        showNotification("K3 debe ser un número válido", "warning");
        k3Input.value = deviceData.gains.k3;
        return;
    }
    
    if (isNaN(newK4)) {
        showNotification("K4 debe ser un número válido", "warning");
        k4Input.value = deviceData.gains.k4;
        return;
    }
    
    // Actualizar datos
    deviceData.gains.k1 = newK1;
    deviceData.gains.k2 = newK2;
    deviceData.gains.k3 = newK3;
    deviceData.gains.k4 = newK4;
    
    // Actualizar interfaz
    updateUI(deviceData);
    
    // Mostrar mensaje de éxito
    showNotification(`Ganancias actualizadas: K1=${newK1}, K2=${newK2}, K3=${newK3}, K4=${newK4}`, "success");
    
    // Simular envío al dispositivo (en un proyecto real, aquí harías una petición HTTP)
    console.log("Enviando ganancias al dispositivo:", { 
        k1: newK1, 
        k2: newK2, 
        k3: newK3, 
        k4: newK4 
    });
}

// Función para mostrar notificaciones
function showNotification(message, type) {
    // Crear elemento de notificación
    const notification = document.createElement('div');
    notification.textContent = message;
    notification.style.position = 'fixed';
    notification.style.top = '20px';
    notification.style.right = '20px';
    notification.style.padding = '15px 20px';
    notification.style.borderRadius = '8px';
    notification.style.fontWeight = 'bold';
    notification.style.zIndex = '1000';
    notification.style.boxShadow = '0 5px 15px rgba(0,0,0,0.3)';
    
    // Estilo según tipo
    if (type === 'success') {
        notification.style.backgroundColor = '#4dff88';
        notification.style.color = '#1a1a2e';
    } else if (type === 'warning') {
        notification.style.backgroundColor = '#ff9966';
        notification.style.color = '#1a1a2e';
    } else if (type === 'info') {
        notification.style.backgroundColor = '#4cc9f0';
        notification.style.color = '#1a1a2e';
    } else {
        notification.style.backgroundColor = '#7209b7';
        notification.style.color = 'white';
    }
    
    // Agregar al documento
    document.body.appendChild(notification);
    
    // Eliminar después de 3 segundos
    setTimeout(() => {
        notification.style.opacity = '0';
        notification.style.transition = 'opacity 0.5s';
        setTimeout(() => {
            document.body.removeChild(notification);
        }, 500);
    }, 3000);
}

// Evento para el botón de conexión
connectBtn.addEventListener('click', function() {
    if (!isConnected) {
        // Conectar
        isConnected = true;
        deviceData.connection.status = "CONECTADO";
        
        // Iniciar intervalo de actualización de datos
        dataInterval = setInterval(generateSimulatedData, 1000);
        
        // Mostrar mensaje
        showNotification("Dispositivo conectado exitosamente", "success");
    } else {
        // Desconectar
        isConnected = false;
        isBalancing = false;
        if (isLogging) stopLogging();
        deviceData.connection.status = "NO CONECTADO";
        
        // Detener intervalo de datos
        clearInterval(dataInterval);
        
        // Resetear datos a cero
        deviceData.connection.dataPoints = 0;
        generateSimulatedData();
        
        // Mostrar mensaje
        showNotification("Dispositivo desconectado", "warning");
    }
    
    updateUI(deviceData);
});

// Evento para el botón de balance
balanceBtn.addEventListener('click', function() {
    if (!isBalancing) {
        // Activar balance
        isBalancing = true;
        deviceData.balance.status = "ACTIVO";
        showNotification("Modo de balance activado", "success");
    } else {
        // Desactivar balance
        isBalancing = false;
        if (isLogging) stopLogging();
        deviceData.balance.status = "INACTIVO";
        showNotification("Modo de balance desactivado", "info");
    }
    
    updateUI(deviceData);
});

// Evento para el botón de actualizar ganancias
updateGainsBtn.addEventListener('click', updateGainsValues);

// Evento para el botón de limpiar gráficas
clearChartsBtn.addEventListener('click', clearCharts);

// Eventos para registro de datos
startLogBtn.addEventListener('click', startLogging);
stopLogBtn.addEventListener('click', stopLogging);
downloadLogBtn.addEventListener('click', downloadLog);
clearLogBtn.addEventListener('click', clearLog);

// Evento para permitir Enter en los inputs de ganancias
k1Input.addEventListener('keypress', function(e) {
    if (e.key === 'Enter') updateGainsValues();
});

k2Input.addEventListener('keypress', function(e) {
    if (e.key === 'Enter') updateGainsValues();
});

k3Input.addEventListener('keypress', function(e) {
    if (e.key === 'Enter') updateGainsValues();
});

k4Input.addEventListener('keypress', function(e) {
    if (e.key === 'Enter') updateGainsValues();
});

// Inicializar gráficas
initializeCharts();

// Inicializar la interfaz con datos iniciales
updateUI(deviceData);

// Inicializar estadísticas del log
updateLogStats();

// Mostrar ejemplo de JSON en consola
console.log("Datos iniciales en formato JSON:");
console.log(JSON.stringify(deviceData, null, 2));