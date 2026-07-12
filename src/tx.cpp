#include <SPI.h>
#include <wireless/myLora.h>

void handleSerial();

void setup() {
    Serial.begin(9600);
    while (!Serial);
    Serial.println("LoRa Transmitter 시작 중...");
    setupLora();
}

void loop() {
    handleSerial();
    delay(100);
}

void handleSerial() {
    if (Serial.available() == 0) { return; }

    String message = "";
    
    while (Serial.available() > 0) {
        char c = (char)Serial.read();
        
        if (c == '\n') {
            break; 
        }
        
        if (c != '\r') {
            message += c;
        }
        
        delay(50); 
    }

    if (message.length() > 0) {
        Serial.println("메시지 전송: " + message);
        sendLoraMessage(message);
    }
}