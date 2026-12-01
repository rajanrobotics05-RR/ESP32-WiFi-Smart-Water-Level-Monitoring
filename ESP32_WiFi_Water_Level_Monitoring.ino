
/*
  ESP32 Wi-Fi Smart Water Tank Level Monitoring

  Board  : ESP32 DevKit V1
  Sensor : HC-SR04

  TRIG   : GPIO 5
  ECHO   : GPIO 18 (Voltage Divider)

  Developed by: Rajan Robotics
  Vision to Reality
*/

#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// Sensor pins
#define TRIG_PIN 5
#define ECHO_PIN 18

// Set actual internal tank height in cm
const float TANK_HEIGHT = 30.0;

// Web server
WebServer server(80);

// Read ultrasonic distance
float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2.0;

  return distance;
}

// Average multiple valid readings
float getAverageDistance() {

  float total = 0;
  int validReadings = 0;

  for (int i = 0; i < 5; i++) {

    float distance = getDistance();

    if (distance >= 2.0 && distance <= 400.0) {
      total += distance;
      validReadings++;
    }

    delay(60);
  }

  if (validReadings == 0) {
    return -1;
  }

  return total / validReadings;
}

// Dashboard HTML
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>Rajan Robotics Water Monitor</title>

<style>

body {
  font-family: Arial;
  text-align: center;
  background: #eef2f7;
  padding: 15px;
}

.container {
  background: white;
  max-width: 400px;
  margin: auto;
  padding: 25px;
  border-radius: 15px;
  box-shadow: 0 3px 12px #aaa;
}

h1 {
  color: #d71920;
}

.level {
  font-size: 48px;
  font-weight: bold;
  color: #174ea6;
  margin: 15px;
}

.bar {
  background: #ddd;
  height: 25px;
  border-radius: 20px;
  overflow: hidden;
  margin: 20px 0;
}

.fill {
  background: #1688d4;
  height: 100%;
  width: 0%;
  transition: width 0.5s;
}

.info {
  font-size: 18px;
  margin: 12px;
}

.status {
  font-weight: bold;
  color: #1688d4;
}

.footer {
  margin-top: 25px;
  color: #777;
}

</style>
</head>

<body>

<div class="container">

<h1>RAJAN ROBOTICS</h1>

<h2>Smart Water Tank Monitor</h2>

<p>Water Level</p>

<div class="level">
<span id="percentage">--</span>%
</div>

<div class="bar">
  <div class="fill" id="fill"></div>
</div>

<div class="info">
Water Height:
<span id="water">--</span> cm
</div>

<div class="info">
Empty Distance:
<span id="distance">--</span> cm
</div>

<div class="info">
Tank Status:
<span class="status" id="status">Loading</span>
</div>

<p id="connection">Connecting to sensor...</p>

<div class="footer">
Vision to Reality
</div>

</div>

<script>

function updateWaterLevel() {

  fetch('/data')

  .then(response => response.json())

  .then(data => {

    if (!data.valid) {

      document.getElementById("connection").innerHTML =
        "Sensor reading unavailable";

      document.getElementById("percentage").innerHTML = "--";
      document.getElementById("water").innerHTML = "--";
      document.getElementById("distance").innerHTML = "--";
      document.getElementById("status").innerHTML = "--";
      document.getElementById("fill").style.width = "0%";

      return;
    }

    document.getElementById("percentage").innerHTML =
      data.percentage;

    document.getElementById("water").innerHTML =
      data.waterLevel;

    document.getElementById("distance").innerHTML =
      data.distance;

    document.getElementById("status").innerHTML =
      data.status;

    document.getElementById("fill").style.width =
      data.percentage + "%";

    document.getElementById("connection").innerHTML =
      "Sensor Connected";

  })

  .catch(error => {

    document.getElementById("connection").innerHTML =
      "Connection Error";

  });
}

setInterval(updateWaterLevel, 1000);

updateWaterLevel();

</script>

</body>
</html>
)rawliteral";

// Main dashboard
void handleRoot() {
  server.send(200, "text/html", webpage);
}

// Water level data endpoint
void handleData() {

  float distance = getAverageDistance();

  if (distance < 0) {

    server.send(
      200,
      "application/json",
      "{\"valid\":false}"
    );

    return;
  }

  // Calculate water height
  float waterLevel = TANK_HEIGHT - distance;

  // Limit water level
  waterLevel = constrain(
    waterLevel, 0.0, TANK_HEIGHT
  );

  // Calculate percentage
  float percentage =
    (waterLevel / TANK_HEIGHT) * 100.0;

  // Determine tank status
  String status;

  if (percentage >= 95) {
    status = "FULL";
  }
  else if (percentage > 75) {
    status = "HIGH";
  }
  else if (percentage > 25) {
    status = "MEDIUM";
  }
  else {
    status = "LOW";
  }

  // Create JSON response
  String json = "{";

  json += "\"valid\":true,";
  json += "\"distance\":" + String(distance, 1) + ",";
  json += "\"waterLevel\":" + String(waterLevel, 1) + ",";
  json += "\"percentage\":" + String(percentage, 1) + ",";
  json += "\"status\":\"" + status + "\"";

  json += "}";

  server.send(
    200,
    "application/json",
    json
  );

  // Serial Monitor output
  Serial.print("Distance: ");
  Serial.print(distance, 1);
  Serial.print(" cm | Water Level: ");

  Serial.print(waterLevel, 1);
  Serial.print(" cm | Percentage: ");

  Serial.print(percentage, 1);
  Serial.print("% | Status: ");

  Serial.println(status);
}

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("Smart Water Tank Monitoring");
  Serial.println("----------------------------");

  // Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);

  Serial.print("Wi-Fi Name: ");
  Serial.println(ssid);

  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Configure web server
  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();

  Serial.println("Web Server Started!");
  Serial.println("Open http://192.168.4.1");
}

void loop() {

  server.handleClient();

}
