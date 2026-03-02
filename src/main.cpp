#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "CLARO_WIFI240";
const char* password = "CLAROI240";

#define LED_PIN 2

WebServer server(80);
bool ledState = false;

void handleRoot() {
    String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 Control</title>
<style>
body {
    margin:0;
    font-family: Arial, sans-serif;
    background: linear-gradient(135deg, #1f1f1f, #2c3e50);
    color: white;
    display:flex;
    justify-content:center;
    align-items:center;
    height:100vh;
}

.card {
    background:#2c2c2c;
    padding:40px;
    border-radius:20px;
    box-shadow:0 10px 30px rgba(0,0,0,0.5);
    text-align:center;
    width:300px;
}

h1 {
    margin-bottom:20px;
}

.status {
    margin:20px 0;
    font-size:18px;
}

button {
    padding:15px 30px;
    font-size:18px;
    border:none;
    border-radius:50px;
    cursor:pointer;
    transition:0.3s;
}

.on {
    background:#00c853;
    color:white;
}

.off {
    background:#d50000;
    color:white;
}

button:hover {
    transform:scale(1.05);
}
</style>
</head>
<body>

<div class="card">
    <h1>ESP32 LED</h1>
    <div class="status">
        Estado: <strong id="state">)rawliteral";

    html += (ledState ? "ENCENDIDO" : "APAGADO");

    html += R"rawliteral(</strong>
    </div>
    <button onclick="toggle()" class=")rawliteral";

    html += (ledState ? "off" : "on");

    html += R"rawliteral(">
        Cambiar Estado
    </button>
</div>

<script>
function toggle() {
    fetch("/toggle")
    .then(() => {
        location.reload();
    });
}
</script>

</body>
</html>
)rawliteral";

    server.send(200, "text/html", html);
}

void handleToggle() {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
    server.sendHeader("Location", "/");
    server.send(303);
}

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    WiFi.begin(ssid, password);
    Serial.print("Conectando");

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nConectado!");
    Serial.println(WiFi.localIP());

    server.on("/", handleRoot);
    server.on("/toggle", handleToggle);
    server.begin();
}

void loop() {
    server.handleClient();
}