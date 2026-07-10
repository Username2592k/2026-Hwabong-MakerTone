#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <LoRa.h>
#include "lora.h"
#include "pinConfig.h"

String readLoraMessage();
String sendLoraMessage(String message);

void setupLora(){
    Serial.println("LoRa Receiver 시작 중...");

    LoRa.setPins(SS_PIN, RST_PIN, DIO0_PIN);
    if (!LoRa.begin(920E6)){
        Serial.println("[실패] LoRa 초기화 실패");
        while (1);
    }

    Serial.println("[성공] LoRa 초기화 성공! 데이터를 기다리는 중...");
}

String readLoraMessage(){
    int packetSize = LoRa.parsePacket();

    if (packetSize == 0) {
        return "";
    }


    String message = "";
    while (LoRa.available()) {
        message += (char)LoRa.read();
    }

    return message;
}

String sendLoraMessage(String message){
    LoRa.beginPacket();
    LoRa.print(message);
    LoRa.endPacket();
}