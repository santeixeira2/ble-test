#ifndef BLE_MODULE_H
#define BLE_MODULE_H

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// BLE Service and Characteristic UUIDs
#define SERVICE_UUID "19B10000-E8F2-537E-4F6C-D104768A1214"
#define TEMP_CHAR_UUID "19B10001-E8F2-537E-4F6C-D104768A1214"
#define HUMIDITY_CHAR_UUID "19B10002-E8F2-537E-4F6C-D104768A1214"

// BLE device name
#define BLE_DEVICE_NAME "DHT11-Sensor"

// Forward declaration
class BLEModule;

// BLE Server Callbacks - declare class first
class MyServerCallbacks: public BLEServerCallbacks {
public:
    void onConnect(BLEServer* pServer);
    void onDisconnect(BLEServer* pServer);
};

// BLE Module Class
class BLEModule {
public:
    static BLEServer* pServer;
    static BLECharacteristic* pTempCharacteristic;
    static BLECharacteristic* pHumidityCharacteristic;
    static bool deviceConnected;
    static bool oldDeviceConnected;

    // Initialize BLE
    static void init() {
        BLEDevice::init(BLE_DEVICE_NAME);
        pServer = BLEDevice::createServer();
        pServer->setCallbacks(new MyServerCallbacks());

        // Create BLE Service
        BLEService *pService = pServer->createService(SERVICE_UUID);

        // Create Temperature Characteristic
        pTempCharacteristic = pService->createCharacteristic(
                            TEMP_CHAR_UUID,
                            BLECharacteristic::PROPERTY_READ   |
                            BLECharacteristic::PROPERTY_NOTIFY
                          );
        pTempCharacteristic->addDescriptor(new BLE2902());

        // Create Humidity Characteristic
        pHumidityCharacteristic = pService->createCharacteristic(
                            HUMIDITY_CHAR_UUID,
                            BLECharacteristic::PROPERTY_READ   |
                            BLECharacteristic::PROPERTY_NOTIFY
                          );
        pHumidityCharacteristic->addDescriptor(new BLE2902());

        // Start the service
        pService->start();

        // Start advertising
        BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
        pAdvertising->addServiceUUID(SERVICE_UUID);
        pAdvertising->setScanResponse(false);
        pAdvertising->setMinPreferred(0x0);  // set value to 0x00 to not advertise this parameter
        BLEDevice::startAdvertising();
        
        Serial.println("BLE initialized and advertising as 'DHT11-Sensor'");
        Serial.println("Waiting for BLE client connection...");
    }

    // Handle BLE connection/disconnection
    static void handleConnection() {
        // Handle BLE disconnection and restart advertising
        if (!deviceConnected && oldDeviceConnected) {
            delay(500); // give the bluetooth stack the chance to get things ready
            pServer->startAdvertising(); // restart advertising
            Serial.println("Restarting BLE advertising...");
            oldDeviceConnected = deviceConnected;
        }
        
        // Handle new BLE connection
        if (deviceConnected && !oldDeviceConnected) {
            oldDeviceConnected = deviceConnected;
        }
    }

    // Send temperature and humidity data via BLE
    static void sendData(float temperature, float humidity) {
        if (deviceConnected) {
            // Convert float to string for BLE transmission
            char tempStr[10];
            char humidityStr[10];
            
            dtostrf(temperature, 4, 2, tempStr);
            dtostrf(humidity, 4, 2, humidityStr);
            
            // Update BLE characteristics
            pTempCharacteristic->setValue(tempStr);
            pTempCharacteristic->notify();
            
            pHumidityCharacteristic->setValue(humidityStr);
            pHumidityCharacteristic->notify();
            
            Serial.print("BLE: Sent Temp=");
            Serial.print(tempStr);
            Serial.print("°C, Humidity=");
            Serial.print(humidityStr);
            Serial.println("%");
        }
    }

    // Check if BLE client is connected
    static bool isConnected() {
        return deviceConnected;
    }
};

// Static member definitions
BLEServer* BLEModule::pServer = NULL;
BLECharacteristic* BLEModule::pTempCharacteristic = NULL;
BLECharacteristic* BLEModule::pHumidityCharacteristic = NULL;
bool BLEModule::deviceConnected = false;
bool BLEModule::oldDeviceConnected = false;

// Define MyServerCallbacks methods after BLEModule is fully defined
inline void MyServerCallbacks::onConnect(BLEServer* pServer) {
    BLEModule::deviceConnected = true;
    Serial.println("BLE Client connected");
}

inline void MyServerCallbacks::onDisconnect(BLEServer* pServer) {
    BLEModule::deviceConnected = false;
    Serial.println("BLE Client disconnected");
}

#endif // BLE_MODULE_H
