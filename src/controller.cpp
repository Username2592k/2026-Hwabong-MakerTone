#pragma once
#include "myLora.h"

void handleSerial();

void setup(){
    Serial.begin(115200);
    while (!Serial);
    setupLora();
}

void loop(){
    handleSerial();
    delay(50);
}

void handleSerial(){
    String message = "";
    while (Serial.available()) {
        message += (char)Serial.read();
    }

    sendLoraMessage(message);
}