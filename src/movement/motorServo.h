#pragma once
#include <Arduino.h>
#include <ESP32Servo.h>
#include <config/pinConfig.h>

namespace motorServo{
    void setupMotorServo();
    void setServo1(int angle);
}