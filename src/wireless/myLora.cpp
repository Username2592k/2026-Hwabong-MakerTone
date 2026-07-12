#include "myLora.h"

void setupLora(){
    delay(100);
    Serial.println("LoRa 시작 중...");
    Serial.println("LoRa 모드: " + String(CONF_TAG == TAG_RX ? "RX" : "TX"));

    SPI.begin(MY_SCK_PIN, MY_MISO_PIN, MY_MOSI_PIN, MY_SS_PIN);
    LoRa.setPins(MY_SS_PIN, MY_RST_PIN, MY_DIO0_PIN);
    if (!LoRa.begin(920E6)){
        Serial.println("[실패] LoRa 초기화 실패");
        return;
    }

    Serial.println("[성공] LoRa 초기화 성공! 데이터를 기다리는 중...?");
}

String readLoraMessage(){
    int packetSize = LoRa.parsePacket();

    if (packetSize == 0) {
        return "";
    }

    Serial.print("packetSize: ");
    Serial.println(packetSize);

    String message = "";
    unsigned long start = millis();
    while (LoRa.available()) {
        message += (char)LoRa.read();
        if (millis() - start > 2000) {
            Serial.println("[경고] read 루프 타임아웃!");
            break;
        }
    }
    return message;
}

void sendLoraMessage(String message){
    LoRa.beginPacket();
    LoRa.print(message);
    LoRa.endPacket();
}