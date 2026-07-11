#pragma once
#include <SPI.h>
#include <wireless/lora.h>
#include <wireless/bluetooth.h>

void setup(){
    Serial.begin(115200);
    while (!Serial);
    setupBluetooth("Hwabong-MakerTone");
}

void loop(){
    delay(50);
    String message = readBluetoothMessage();
    
    if (message != ""){
        Serial.println(message);
    }
}