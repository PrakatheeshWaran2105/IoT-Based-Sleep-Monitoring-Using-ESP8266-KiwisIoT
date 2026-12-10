

#include <ESP8266WiFi.h>
#include <Wire.h>
#include <KiwisIoT.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>

// ------------ WIFI CONFIGURATION ------------

const char* ssid = "wifiname";
const char* pass = "wifipassword";

// ------------ KIWISIOT CONFIGURATION ------------

const char* topic = "dash_ID";

KiwisIoT kiwisiot(ssid, pass, topic);

// ------------ SENSOR PINS ------------

#define DHTPIN D4
#define DHTTYPE DHT11

#define SDA_PIN D2
#define SCL_PIN D1

// ------------ SENSOR OBJECTS ------------

DHT dht(DHTPIN, DHTTYPE);
Adafruit_MPU6050 mpu;

// ------------ SETTINGS ------------

const float MOVEMENT_THRESHOLD = 1.5;

unsigned long previousMillis = 0;
const unsigned long sendInterval = 3000;

// ------------ SENSOR VARIABLES ------------

float temperature = 0;
float humidity = 0;
float movementIntensity = 0;

int movementStatus = 0;

// ------------ SETUP ------------

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("==================================");
  Serial.println("   SLEEP MONITORING SYSTEM");
  Serial.println("   NodeMCU ESP8266 + KiwisIoT");
  Serial.println("==================================");

  // Initialize I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize DHT11
  dht.begin();

  Serial.println("DHT11 Initialized");

  // Initialize MPU6050
  if (!mpu.begin(0x68)) {

    Serial.println("ERROR: MPU6050 NOT DETECTED!");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("MPU6050 Connected!");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  // Initialize KiwisIoT
  Serial.println();
  Serial.println("Connecting to KiwisIoT...");

  kiwisiot.begin();

  Serial.println("KiwisIoT Initialized!");

  Serial.println("System Ready!");
}

// ------------ READ SENSORS ------------

void readSensors() {

  // Read temperature and humidity
  float tempValue = dht.readTemperature();
  float humValue = dht.readHumidity();

  if (isnan(tempValue) || isnan(humValue)) {

    Serial.println("DHT11 ERROR: Check connections!");

    temperature = -1;
    humidity = -1;

  } else {

    temperature = tempValue;
    humidity = humValue;
  }

  // Read MPU6050
  sensors_event_t acceleration;
  sensors_event_t gyro;
  sensors_event_t sensorTemp;

  mpu.getEvent(
    &acceleration,
    &gyro,
    &sensorTemp
  );

  // Calculate acceleration magnitude
  float totalAcceleration = sqrt(
    acceleration.acceleration.x *
    acceleration.acceleration.x +

    acceleration.acceleration.y *
    acceleration.acceleration.y +

    acceleration.acceleration.z *
    acceleration.acceleration.z
  );

  // Estimate movement intensity
  movementIntensity = abs(totalAcceleration - 9.81);

  // Movement status
  if (movementIntensity > MOVEMENT_THRESHOLD) {

    movementStatus = 1;

  } else {

    movementStatus = 0;
  }
}

// ------------ SEND DATA TO KIWISIOT ------------

void sendToKiwisIoT() {

  // Channel 0 - Temperature
  if (temperature >= 0) {

    String temperatureData = String(temperature, 2);

    kiwisiot.send("0", temperatureData);

    Serial.print("Sent Temperature: ");
    Serial.println(temperatureData);
  }

  // Channel 1 - Humidity
  if (humidity >= 0) {

    String humidityData = String(humidity, 2);

    kiwisiot.send("1", humidityData);

    Serial.print("Sent Humidity: ");
    Serial.println(humidityData);
  }

  // Channel 2 - Movement Intensity
  String movementData = String(movementIntensity, 2);

  kiwisiot.send("2", movementData);

  Serial.print("Sent Movement Intensity: ");
  Serial.println(movementData);

  // Channel 3 - Movement Status
  String statusData = String(movementStatus);

  kiwisiot.send("3", statusData);

  Serial.print("Sent Movement Status: ");
  Serial.println(statusData);

  Serial.println("Data sent to KiwisIoT!");
}

// ------------ DISPLAY SENSOR DATA ------------

void displayData() {

  Serial.println();
  Serial.println("========== SLEEP MONITOR ==========");

  if (temperature >= 0) {

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

  } else {

    Serial.println("Temperature: SENSOR ERROR");
  }

  if (humidity >= 0) {

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

  } else {

    Serial.println("Humidity: SENSOR ERROR");
  }

  Serial.print("Movement Intensity: ");
  Serial.println(movementIntensity, 2);

  Serial.print("Movement Status: ");

  if (movementStatus == 1) {
    Serial.println("HIGH");
  } else {
    Serial.println("LOW");
  }

  Serial.println("===================================");
}

// ------------ MAIN LOOP ------------

void loop() {

  // Maintain KiwisIoT connection
  kiwisiot.run();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= sendInterval) {

    previousMillis = currentMillis;

    readSensors();

    displayData();

    sendToKiwisIoT();
  }

  delay(10);
}
