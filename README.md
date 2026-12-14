# ESP32-Motion-Security-Light-L3
ESP32-based motion detection system with WiFi, MQTT, reconnection and offline data buffering.
# ESP32 Motion Security Light – Level 3

## Project Overview
This project uses an ESP32 and PIR motion sensor to detect movement and control an LED. It is designed to send sensor readings through WiFi using MQTT.

## Components
- ESP32
- PIR Motion Sensor
- LED
- 220Ω Resistor

## Pin Connections

| Component | ESP32 Pin |
|---|---|
| PIR OUT | GPIO 13 |
| PIR VCC | 5V |
| PIR GND | GND |
| LED (+), through resistor | GPIO 25 |
| LED (-) | GND |

## Planned Features
- Motion detection using a PIR sensor
- WiFi connectivity
- MQTT data publishing
- Automatic reconnection
- Temporary buffering of readings when offline

## Project Status
Circuit setup and code implementation are in progress. MQTT publishing, reconnection, and offline buffering will be documented after testing.



## How to Run
1. Open the project in Wokwi.
2. Add the PubSubClient library.
3. Start the ESP32 simulation.
4. Open the Serial Monitor.
5. Trigger the PIR sensor to observe LED ON/OFF status.

## Expected Output
- No motion: LED OFF
- Motion detected: LED ON
- WiFi and MQTT connectivity
- Offline readings stored for later publishing

## Project Files
- `wifi-scan.ino` – ESP32 source code
- `README.md` – Project documentation

## Note
The LED images in this repository are reference illustrations. Actual simulation results should be verified separately.

## Simulation
The project is being developed using the Wokwi ESP32 simulator.

## Author
B.Tech ECE Student
