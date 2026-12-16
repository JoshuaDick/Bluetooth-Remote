
#define DISABLE_CODE_FOR_RECEIVER   
#define NO_LED_FEEDBACK_CODE        
#include <Arduino.h>
#include <IRremote.hpp>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

//UUIDs can be randomly generated from uuidgenerator.net
#define SERVICE_UUID "[INSERT_UUID]"
#define CHARACTERISTIC_UUID "[INSERT_UUID]"

// BLE Server variables
BLEServer *pServer = nullptr;
BLECharacteristic *pCharacteristic = nullptr;
bool deviceConnected = false;
bool oldDeviceConnected = false;

// BLE Server Class Override
class serverCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    deviceConnected = true;
    digitalWrite(LED_BUILTIN,LOW);
  }
  void onDisconnect(BLEServer *pServer) {
    deviceConnected = false;
    digitalWrite(LED_BUILTIN,HIGH);
  }
};

// BLE Characteristic Class Override
class characteristicCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    String value = pCharacteristic->getValue();
    if (value.length() > 0) {
      Serial.print("Received from Client: ");
      Serial.println(value);
    }
  }
};



// IR LED variables
const uint8_t IR_SEND_PIN = D8;
const uint8_t YAMAHA_ADDR = 0x7A;
const uint8_t COMMAND     = 0x1F;  


void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN,OUTPUT);
  digitalWrite(LED_BUILTIN,HIGH);

  BLEDevice::init("Remote");
  //init server
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new serverCallbacks());

  //init service
  BLEService *pService = pServer->createService(SERVICE_UUID);
  pCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_READ | 
    BLECharacteristic::PROPERTY_WRITE | 
    BLECharacteristic::PROPERTY_NOTIFY
  );

  pCharacteristic->addDescriptor(new BLE2902());
  pCharacteristic->setCallbacks(new characteristicCallbacks());
  pCharacteristic->setValue("Howdy :P");
  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->start();

  IrSender.begin(IR_SEND_PIN);
  //IrSender.sendNEC(YAMAHA_ADDR, COMMAND, 0); 
}

void loop() {
  // BLE connection loop
  if (deviceConnected) {
    Serial.println("Device is connected");
    delay(1000);

  }
  if (!deviceConnected && oldDeviceConnected) {
    delay(500);
    pServer->startAdvertising();
    oldDeviceConnected = deviceConnected;
  }
  if (deviceConnected && !oldDeviceConnected) {
    oldDeviceConnected = deviceConnected;
  }
    
}