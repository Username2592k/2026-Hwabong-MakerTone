#include "motorDC.h"

int motor1Dir = 0;
int motor2Dir = 0;
int motor1Speed = 0;
int motor2Speed = 0;
int motor1Running = 0;
int motor2Running = 0;

bool securityEnabled = true;
int securitySpeedLimit = 40;

namespace motorDC{
    void setSecurityEnabled(bool enabled) {
        securityEnabled = enabled;
        printf("[WARNING] Security %s\n", enabled ? "enabled" : "disabled");
    }

    pair<int, int> getMotor1State() {
        return make_pair(motor1Dir, motor1Speed);
    }

    pair<int, int> getMotor2State() {
        return make_pair(motor2Dir, motor2Speed);
    }

    void setupMotorDC() {
        pinMode(MY_AIN1_PIN, OUTPUT);
        pinMode(MY_BIN1_PIN, OUTPUT);
        pinMode(MY_PWMA_PIN, OUTPUT);
        pinMode(MY_EN1_PIN, OUTPUT);
        
        pinMode(MY_AIN2_PIN, OUTPUT);
        pinMode(MY_BIN2_PIN, OUTPUT);
        pinMode(MY_PWMB_PIN, OUTPUT);
        pinMode(MY_EN2_PIN, OUTPUT);
    }

    void setMotor1(int dir, int speed, int running) {
        if (dir == -255) { 
            dir = motor1Dir;
        } else motor1Dir = dir;
        if (speed == -255) {
            speed = min(motor1Speed, securityEnabled ? securitySpeedLimit : numeric_limits<int>::max());
        } else motor1Speed = speed;
        if (running == -1) {
            running = motor1Running;
        } else motor1Running = running;

        if (dir == -1) {
            digitalWrite(MY_AIN1_PIN, HIGH);
            digitalWrite(MY_BIN1_PIN, LOW);
        } 
        else if (dir == 1) {
            digitalWrite(MY_AIN1_PIN, LOW);
            digitalWrite(MY_BIN1_PIN, HIGH);
        } 
        else if (dir == 0) {
            digitalWrite(MY_AIN1_PIN, LOW);
            digitalWrite(MY_BIN1_PIN, LOW);
        }
        analogWrite(MY_PWMA_PIN, speed);
        digitalWrite(MY_EN1_PIN, running);
    }

    void setMotor2(int dir, int speed, int running) {
        if (dir == -255) { 
            dir = motor2Dir;
        } else motor2Dir = dir;
        if (speed == -255) {
            speed = min(motor2Speed, securityEnabled ? securitySpeedLimit : numeric_limits<int>::max());
        } else motor2Speed = speed;
        if (running == -1) {
            running = motor2Running;
        } else motor2Running = running;

        if (dir == -1) {
            digitalWrite(MY_AIN2_PIN, HIGH);
            digitalWrite(MY_BIN2_PIN, LOW);
        } 
        else if (dir == 1) {
            digitalWrite(MY_AIN2_PIN, LOW);
            digitalWrite(MY_BIN2_PIN, HIGH);
        } 
        else if (dir == 0) {
            digitalWrite(MY_AIN2_PIN, LOW);
            digitalWrite(MY_BIN2_PIN, LOW);
        }
        analogWrite(MY_PWMB_PIN, speed);
        digitalWrite(MY_EN2_PIN, running);
    }

    void resetMotors() {
        motor1Dir = 0;
        motor2Dir = 0;
        motor1Speed = 0;
        motor2Speed = 0;
        motor1Running = 1;
        motor2Running = 1;
        setMotor1(motor1Dir, motor1Speed, motor1Running);
        setMotor2(motor2Dir, motor2Speed, motor2Running);
    }

    void stopMotors() {
        setMotor1(0, 0, 0);
        setMotor2(0, 0, 0);
    }
}