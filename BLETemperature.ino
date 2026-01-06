/*
 * DHT11 Temperature and Humidity Sensor with BLE
 * 
 * Note: DHT11 measures Temperature and Humidity, not Pressure.
 * For pressure measurements, you would need a sensor like BMP280 or BME280.
 * 
 * This sketch reads temperature and humidity from DHT11 sensor
 * and sends the values via BLE every 2 seconds.
 * 
 * Hardware Connections:
 * - DHT11 VCC -> ESP32 3.3V (or 5V if your ESP32 board has 5V pin)
 * - DHT11 GND -> ESP32 GND
 * - DHT11 DATA -> ESP32 GPIO Pin 2 (or any GPIO pin)
 * - Add a 10kΩ pull-up resistor between DATA and VCC
 * 
 * BLE Service UUID: 19B10000-E8F2-537E-4F6C-D104768A1214
 * Temperature Characteristic: 19B10001-E8F2-537E-4F6C-D104768A1214
 * Humidity Characteristic: 19B10002-E8F2-537E-4F6C-D104768A1214
 */

// DHT library
#include <DHT.h>

// BLE Module
#include "BLEModule.h"

// Define the pin connected to DHT11 data pin
#define DHTPIN 2

// Define the type of DHT sensor (DHT11)
#define DHTTYPE DHT11

// Initialize DHT sensor
DHT dht(DHTPIN, DHTTYPE);

// Delay between readings (2 seconds = 2000 milliseconds)
const unsigned long DELAY_MS = 2000;

void setup() {
  // Initialize serial communication at 115200 baud (ESP32 default)
  Serial.begin(115200);
  
  // Wait for serial port to connect (useful for USB serial)
  // Note: ESP32 may not wait, so we use a small delay instead
  delay(1000);
  
  Serial.println("DHT11 Temperature and Humidity Sensor with BLE");
  Serial.println("==============================================");
  
  // Initialize DHT sensor
  dht.begin();
  Serial.println("DHT sensor initialized");
  
  // Initialize BLE Module
  BLEModule::init();
  
  Serial.println();
}

void loop() {
  // Handle BLE connection/disconnection
  BLEModule::handleConnection();
  
  // Wait 2 seconds between measurements
  delay(DELAY_MS);
  
  // Reading temperature or humidity takes about 250 milliseconds
  // Sensor readings may also be up to 2 seconds old (slow sensor)
  
  // Read humidity
  float humidity = dht.readHumidity();
  
  // Read temperature as Celsius (default)
  float temperature = dht.readTemperature();
  
  // Read temperature as Fahrenheit (isFahrenheit = true)
  float fahrenheit = dht.readTemperature(true);
  
  // Check if any reads failed and exit early (to try again)
  if (isnan(humidity) || isnan(temperature) || isnan(fahrenheit)) {
    Serial.println("Error: Failed to read from DHT sensor!");
    return;
  }
  
  // Compute heat index in Fahrenheit (the default)
  float heatIndexF = dht.computeHeatIndex(fahrenheit, humidity);
  
  // Compute heat index in Celsius (isFahrenheit = false)
  float heatIndexC = dht.computeHeatIndex(temperature, humidity, false);
  
  // Print readings to Serial Monitor
  Serial.println("--- Sensor Reading ---");
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");
  
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C | ");
  Serial.print(fahrenheit);
  Serial.println(" °F");
  
  Serial.print("Heat Index: ");
  Serial.print(heatIndexC);
  Serial.print(" °C | ");
  Serial.print(heatIndexF);
  Serial.println(" °F");
  
  // Send data via BLE if connected
  BLEModule::sendData(temperature, humidity);
  
  Serial.println();
}
