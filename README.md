💧 ESP32 Wi-Fi Smart Water Tank Level Monitoring System

Developed by Rajan Robotics
Vision to Reality

📌 Project Overview

The ESP32 Wi-Fi Smart Water Tank Level Monitoring System is an IoT-based project that monitors the water level inside a tank using an HC-SR04 ultrasonic sensor.

The sensor is mounted at the top of the tank and measures the distance between the sensor and the water surface.

The ESP32 calculates the water level and converts it into a percentage based on the configured tank height.

The measured distance, water level percentage and tank status are displayed on a smartphone or computer through a web dashboard hosted by the ESP32.

The ESP32 operates in Wi-Fi Access Point mode, so no external Wi-Fi router or internet connection is required.

🎯 Objectives

- Interface an HC-SR04 ultrasonic sensor with ESP32.
- Measure the distance between the sensor and water surface.
- Calculate the actual water level.
- Convert water level into a percentage.
- Display tank status through a web dashboard.
- Understand Wi-Fi-based IoT monitoring.

🧰 Components Required

S.No.| Component| Quantity
1| ESP32 DevKit V1| 1
2| HC-SR04 Ultrasonic Sensor| 1
3| 1KΩ Resistor| 1
4| 2KΩ Resistor| 1
5| Breadboard| 1
6| Jumper Wires| As required
7| USB Cable| 1
8| Water Container / Tank| 1

🔌 Circuit Connections

HC-SR04 – ESP32 DevKit V1

HC-SR04 Pin| ESP32 Connection
VCC| 5V
GND| GND
TRIG| GPIO 5
ECHO| GPIO 18 through voltage divider

ECHO Voltage Divider

The HC-SR04 ECHO pin produces approximately 5V, while ESP32 GPIO pins operate at 3.3V logic.

Use a voltage divider:

- HC-SR04 ECHO → 1KΩ resistor → GPIO 18
- GPIO 18 → 2KΩ resistor → GND

This reduces the ECHO voltage to approximately 3.3V.

📏 Water Level Calculation

The ultrasonic sensor measures the empty distance between the sensor and the water surface.

Water Level (cm):

Water Level = Tank Height − Measured Distance

Water Level Percentage:

Water Level (%) = (Water Level / Tank Height) × 100

Example

Assume:

- Tank height = 30 cm
- Distance from sensor to water surface = 7.5 cm

Water Level = 30 − 7.5 = 22.5 cm

Water Level Percentage = (22.5 / 30) × 100 = 75%

⚙️ Working Principle

1. ESP32 starts a Wi-Fi Access Point.
2. HC-SR04 sends ultrasonic pulses towards the water surface.
3. The reflected signal is received by the sensor.
4. ESP32 measures the echo time and calculates distance.
5. Water level is calculated using the configured tank height.
6. Water level percentage is calculated.
7. The ESP32 web server provides the updated readings.
8. A smartphone displays the water level and tank status.

📡 Wi-Fi Configuration

Parameter| Value
Wi-Fi Mode| Access Point
SSID| Rajan_Robotics
Password| RR123456
IP Address| 192.168.4.1
Web Server Port| 80

✨ Features

- Ultrasonic water level measurement.
- Water level percentage calculation.
- Wi-Fi-based monitoring.
- Smartphone web dashboard.
- Low, Medium and High water level status.
- Configurable tank height.
- Automatic dashboard updates.
- No external router required.
- No internet connection required.

💻 Software Requirements

- Arduino IDE
- ESP32 Arduino Board Package
- WiFi.h
- WebServer.h

WiFi.h and WebServer.h are included with the ESP32 Arduino board package. No additional libraries are required.

🧪 Testing Procedure

1. Mount the HC-SR04 sensor at the top of the water container.
2. Measure the internal tank height.
3. Update the tank height in the Arduino program.
4. Connect the sensor and voltage divider.
5. Upload the program to ESP32.
6. Open Serial Monitor at 115200 baud.
7. Connect your smartphone to Rajan_Robotics.
8. Open http://192.168.4.1 in a browser.
9. Change the water level and observe the percentage updating.

🏠 Applications

- Domestic water tank monitoring.
- Overhead tank level monitoring prototypes.
- Water storage monitoring.
- Educational IoT demonstrations.
- Smart building automation.
- Water management systems.

🚀 Future Improvements

- Add OLED display.
- Add buzzer alerts for low and high water levels.
- Add automatic water pump control.
- Add cloud-based monitoring.
- Store water level history.
- Develop a mobile application.
- Add multiple tank monitoring.

⚠️ Safety Notes

- Never connect the HC-SR04 ECHO pin directly to an ESP32 GPIO.
- Always use the specified voltage divider or a suitable level shifter.
- The HC-SR04 is not waterproof. Mount it above the water surface and protect it from splashes and condensation.
- This project is a monitoring prototype. Do not connect mains-powered pumps directly to the ESP32.
- Ensure the tank height is measured accurately for correct percentage readings.

📁 Repository Structure

ESP32-WiFi-Smart-Water-Level-Monitoring/
│
├── Code/
│   └── ESP32_WiFi_Water_Level_Monitoring.ino
│
├── Circuit/
│   └── circuit_diagram.png
│
├── Images/
│   └── working_prototype.jpg
│
├── Videos/
│   └── demo_video_link.txt
│
├── README.md
└── LICENSE

👨‍💻 Developed By

Rajan Robotics
Vision to Reality

Government Recognised Enterprise
UDYAM Registration: UDYAM-TN-27-0023934

Learn | Build | Innovate | Inspire

---

⭐ If you find this project useful, consider starring this repository!