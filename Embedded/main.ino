
#define DISABLE_CODE_FOR_RECEIVER   
#define NO_LED_FEEDBACK_CODE        
#include <Arduino.h>
#include <IRremote.hpp>

const uint8_t IR_SEND_PIN = D8;

const uint8_t YAMAHA_ADDR = 0x7A;
const uint8_t COMMAND     = 0x1F;  

void setup() {
  IrSender.begin(IR_SEND_PIN);
  IrSender.sendNEC(YAMAHA_ADDR, COMMAND, 0); 
}

void loop() {
    
}