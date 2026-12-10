# IoT-Based-Sleep-Monitoring-Using-ESP8266-KiwisIoT
The IoT-Based Sleep Monitoring System is an educational IoT project developed using NodeMCU ESP8266, DHT11, and MPU6050 sensors

IoT-Based Sleep Monitoring is an IoT project designed to monitor sleep-related body movement and bedroom environmental conditions using NodeMCU ESP8266, DHT11, and MPU6050 sensors.

**GitHub Description:** IoT-based sleep activity monitoring system using NodeMCU ESP8266, DHT11 temperature and humidity sensor, and MPU6050 accelerometer with real-time monitoring through KiwisIoT.

## About the Project

IoT-Based Sleep Monitoring is an IoT-based monitoring system developed using NodeMCU ESP8266, DHT11, and MPU6050 sensors.

The DHT11 sensor measures room temperature and humidity, while the MPU6050 accelerometer and gyroscope detect movement and changes in body position.

The ESP8266 processes the sensor readings and estimates movement intensity to identify low-movement and movement-detected conditions.

The collected sensor data is transmitted through Wi-Fi to the KiwisIoT cloud platform, allowing users to monitor sleep-related movement activity and bedroom environmental conditions through an online dashboard.

## Component Connections

### DHT11 Sensor

| **Component** | **NodeMCU Pin** |
|---|---|
| DHT11 VCC | 3V3 |
| DHT11 DATA | D4 |
| DHT11 GND | GND |

### MPU6050 Sensor

| **Component** | **NodeMCU Pin** |
|---|---|
| MPU6050 VCC | 3V3 |
| MPU6050 GND | GND |
| MPU6050 SDA | D2 |
| MPU6050 SCL | D1 |
| MPU6050 AD0 | GND |

## Working Process

1. DHT11 measures the surrounding temperature and humidity.
2. MPU6050 continuously measures acceleration and gyroscope values.
3. NodeMCU ESP8266 processes the acceleration readings to calculate movement intensity.
4. The system identifies movement conditions using a configurable threshold.
5. Low movement is represented as 0.
6. Movement detected is represented as 1.
7. ESP8266 transmits the sensor readings to the KiwisIoT dashboard through Wi-Fi.

## KiwisIoT Dashboard Output

The project connects to the KiwisIoT IoT platform for real-time monitoring.

- Channel 0: Temperature (°C)
- Channel 1: Humidity (%)
- Channel 2: Movement Status (0 or 1)

**Movement Status:**
- 0 – Low Movement
- 1 – Movement Detected

The dashboard helps users remotely observe environmental conditions and movement activity.

## Project Applications

- Sleep activity observation
- Bedroom environmental monitoring
- Smart home monitoring systems
- IoT-based student projects
- Long-term movement activity observation

## Conclusion

This project demonstrates how IoT technology can be used to monitor sleep-related movement activity and environmental conditions.

NodeMCU ESP8266, DHT11, and MPU6050 provide an affordable monitoring solution, while KiwisIoT enables real-time cloud-based data visualization.

This is an educational monitoring prototype and is not intended for medical sleep diagnosis or clinical sleep-stage detection.

## Project Link;https://www.hackster.io/prakatheesh2105/iot-based-sleep-monitoring-system-using-esp8266-kiwisiot-c8d324

👉 Learn More

Explore the KiwisIoT platform to connect your IoT devices and build your own real-time monitoring dashboards.

👉 https://kiwisiot.in/
