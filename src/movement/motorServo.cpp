#include "motorServo.h"

Servo myServo;

namespace motorServo{
    void setupMotorServo() {
        myServo.attach(MY_SERVO_PWM_PIN);
    }

    void setServo1(int angle) {
        myServo.write(angle);
    }
}