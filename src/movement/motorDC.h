#pragma once
#include <Arduino.h>
#include <utility>
#include <limits>
#include <ArduinoJson.h>
#include <config/pinConfig.h>
using namespace std;

namespace motorDC{
    pair<int, int> getMotor1State();
    pair<int, int> getMotor2State();

    void setupMotorDC();

    void setMotor1(int dir = -255, int speed = -255, int running = -1);
    void setMotor2(int dir = -255, int speed = -255, int running = -1);

    void resetMotors();
    void stopMotors();
}