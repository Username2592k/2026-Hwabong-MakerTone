#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <wireless/myBluetooth.h>
#include <movement/motorDC.h>
#include <movement/motorServo.h>

void setup(){
    Serial.begin(115200);
    while (!Serial);
    
    myBluetooth::setupBluetooth("Hwabong-MakerTone-Slave");
    // setupLora();
    motorDC::setupMotorDC();
    motorServo::setupMotorServo();

    motorDC::resetMotors();
}

void loop(){
    delay(100);
    // 블루투스 통신
    String message = myBluetooth::readBluetoothMessage();

    // LoRa 통신
    // String message = readLoraMessage();
    // Serial.println("수신된 메시지: " + message);
    
    if (message != ""){
        // JSON 예상
        // {
        //   "motor1"{
        //     "speed": 100,
        //     "direction": 1,
        //     "running": 1
        //   },
        //   "motor2"{
        //     "speed": 100,
        //     "direction": 1,
        //     "running": 1
        //   },
        //   "servo1"{
        //     "angle": 90
        //   }
        // }
        JsonDocument doc;

        DeserializationError error = deserializeJson(doc, message);
        if (!error) {
            if (doc.containsKey("motor1")) {
                JsonObject motor1 = doc["motor1"];
                int speed = motor1["speed"] | -255;
                int direction = motor1["direction"] | -255;
                int running = motor1["running"] | -1;
                motorDC::setMotor1(direction, speed, running);

                Serial.println("[Motor1]-------------------------\nSpeed: " + String(speed) + "\n Direction: " + String(direction) + "\n Running: " + String(running));
            }
            if (doc.containsKey("motor2")) {
                JsonObject motor2 = doc["motor2"];
                int speed = motor2["speed"] | -255;
                int direction = motor2["direction"] | -255;
                int running = motor2["running"] | -1;
                motorDC::setMotor2(direction, speed, running);

                Serial.println("[Motor2]-------------------------\nSpeed: " + String(speed) + "\n Direction: " + String(direction) + "\n Running: " + String(running));
            }
            if (doc.containsKey("servo1")) {
                JsonObject servo1 = doc["servo1"];
                int angle = servo1["angle"] | 90;
                motorServo::setServo1(angle);

                Serial.println("[Servo1]-------------------------\nAngle: " + String(angle));
            }
        } 
        else {
            Serial.print("JSON 파싱 실패: ");
            Serial.println(error.f_str());
        }

        Serial.println("\n" + message);
    }
}