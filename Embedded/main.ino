
#define DISABLE_CODE_FOR_RECEIVER   
#define NO_LED_FEEDBACK_CODE        
#include <Arduino.h>
#include <IRremote.hpp>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

//UUIDs can be randomly generated from uuidgenerator.net
#define SERVICE_UUID "[SERVICE_UUID]"
#define CHARACTERISTIC_UUID "[CHARACTERISTIC_UUID]"

//as written this private key can be sniffed over the air, but this at least prevents a random user from accidentally controlling my remote
#define PRIVATE_KEY "[PRIVATE_KEY]"

// IR Circuit variables
const uint8_t IR_SEND_PIN = D8;
const uint8_t TOGGLE_ADDR = 0x7E;
const uint8_t COMMAND_ADDR = 0x7A;
const uint8_t TOGGLE_POWER = 0x2A;
const uint8_t POWER_ON = 0x7E;
const uint8_t POWER_OFF = 0x7F;
const uint8_t SLEEP = 0x30;
const uint8_t LINE_1 = 0xC1;
const uint8_t LINE_2 = 0x19;
const uint8_t LINE_3 = 0x18;
const uint8_t CD = 0x15;
const uint8_t TUNER = 0x16;
const uint8_t BLUETOOTH = 0x9D;
const uint8_t VOL_UP = 0x1A;
const uint8_t VOL_DOWN = 0x1B;
const uint8_t MUTE = 0x1C;
const uint8_t SPEAKER_A = 0x9A;
const uint8_t SPEAKER_B = 0x9B;
const uint8_t BALANCE_L = 0xBB;
const uint8_t BALANCE_R = 0xBC;
const uint8_t MENU = 0x84;
const uint8_t ENTER = 0xDE;
const uint8_t INFO = 0x27;
const uint8_t DIMMER = 0x82;
const uint8_t BAND = 0xAE;
const uint8_t TUNING_UP = 0x61;
const uint8_t TUNING_DOWN = 0x64;
const uint8_t PRESET_NEXT = 0x5B;
const uint8_t PRESET_PREV = 0x5E;
const uint8_t PLAY_PAUSE = 0x9C;
const uint8_t NEXT_TRACK = 0x9E;
const uint8_t PREV_TRACK = 0x9F;


// BLE Server variables
BLEServer *pServer = nullptr;
BLECharacteristic *pCharacteristic = nullptr;
bool deviceConnected = false;
bool oldDeviceConnected = false;
void processCommand(String input);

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
      Serial.println("Processing " + value);
      processCommand(value);
    }
  }
};

//FNV Hash to convert key and command into an int for the switch case
constexpr uint32_t hashCommand(const char *str, uint32_t hash = 2166136261u) {
  return *str ? hashCommand(str + 1, (hash ^ (uint8_t)*str) * 16777619u) : hash;
}

void processCommand(String input) {
  switch (hashCommand(input.c_str())) {

    
    case hashCommand(PRIVATE_KEY "VolumeUp"): {
      IrSender.sendNEC(COMMAND_ADDR, VOL_UP, 0);
      delay(200);
      IrSender.sendNEC(COMMAND_ADDR,VOL_UP,0);
      break;
    }
    case hashCommand(PRIVATE_KEY "VolumeDown"): {
      IrSender.sendNEC(COMMAND_ADDR, VOL_DOWN, 0);
      delay(200);
      IrSender.sendNEC(COMMAND_ADDR, VOL_DOWN, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "Mute"): {
      IrSender.sendNEC(COMMAND_ADDR, MUTE, 0);
      break;
    }

    
    case hashCommand(PRIVATE_KEY "SpeakerA"): {
      IrSender.sendNEC(COMMAND_ADDR, SPEAKER_A, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "SpeakerB"): {
      IrSender.sendNEC(COMMAND_ADDR, SPEAKER_B, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "BalanceLeft"): {
      IrSender.sendNEC(COMMAND_ADDR, BALANCE_L, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "BalanceRight"): {
      IrSender.sendNEC(COMMAND_ADDR, BALANCE_R, 0);
      break;
    }

    
    case hashCommand(PRIVATE_KEY "Power"): {
      IrSender.sendNEC(TOGGLE_ADDR, TOGGLE_POWER, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "PowerOn"): {
      IrSender.sendNEC(TOGGLE_ADDR, POWER_ON, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "PowerOff"): {
      IrSender.sendNEC(TOGGLE_ADDR, POWER_OFF, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "Sleep"): {
      IrSender.sendNEC(COMMAND_ADDR, SLEEP, 0);
      break;
    }

    
    case hashCommand(PRIVATE_KEY "Bluetooth"): {
      IrSender.sendNEC(COMMAND_ADDR, BLUETOOTH, 0);
      break;
    }

   
    case hashCommand(PRIVATE_KEY "Line1"): {
      IrSender.sendNEC(COMMAND_ADDR, LINE_1, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "Line2"): {
      IrSender.sendNEC(COMMAND_ADDR, LINE_2, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "Line3"): {
      IrSender.sendNEC(COMMAND_ADDR, LINE_3, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "CD"): {
      IrSender.sendNEC(COMMAND_ADDR, CD, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "Tuner"): {
      IrSender.sendNEC(COMMAND_ADDR, TUNER, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "Menu"): {
      IrSender.sendNEC(COMMAND_ADDR, MENU, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "Enter"): {
      IrSender.sendNEC(COMMAND_ADDR, ENTER, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "Info"): {
      IrSender.sendNEC(COMMAND_ADDR, INFO, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "Dimmer"): {
      IrSender.sendNEC(COMMAND_ADDR, DIMMER, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "Band"): {
      IrSender.sendNEC(COMMAND_ADDR, BAND, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "TuningUp"): {
      IrSender.sendNEC(COMMAND_ADDR, TUNING_UP, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "TuningDown"): {
      IrSender.sendNEC(COMMAND_ADDR, TUNING_DOWN, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "PresetNext"): {
      IrSender.sendNEC(COMMAND_ADDR, PRESET_NEXT, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "PresetPrev"): {
      IrSender.sendNEC(COMMAND_ADDR, PRESET_PREV, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "PlayPause"): {
      IrSender.sendNEC(COMMAND_ADDR, PLAY_PAUSE, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "NextTrack"): {
      IrSender.sendNEC(COMMAND_ADDR, NEXT_TRACK, 0);
      break;
    }
    case hashCommand(PRIVATE_KEY "PrevTrack"): {
      IrSender.sendNEC(COMMAND_ADDR, PREV_TRACK, 0);
      break;
    }

    //date lost or lacking correct key. Do nothing
    default: {
      break;
    }

  }
}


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
  delay(200);
}

void loop() {
  if (!deviceConnected && oldDeviceConnected) {
    delay(500);
    pServer->startAdvertising();
    oldDeviceConnected = deviceConnected;
  }
  if (deviceConnected && !oldDeviceConnected) {
    oldDeviceConnected = deviceConnected;
  }
    
}