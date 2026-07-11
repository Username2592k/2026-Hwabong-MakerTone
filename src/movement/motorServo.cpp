#include "motorServo.h"

Servo servo1;

void setupMotorServo() {
    servo1.attach(SERVO_PWM_PIN);
}

void setServo1(int angle) {
    servo1.write(angle);
}