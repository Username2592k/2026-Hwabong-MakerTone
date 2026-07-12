#include <Servo.h>  // 서보 모터 라이브러리 추가

Servo myservo;      // 서보 모터를 제어할 객체 생성

void setup() {
  myservo.attach(9); // 서보 모터 신호선을 9번 핀에 연결
}

void loop() {
  myservo.write(0);   // 서보 모터를 0도로 이동
  delay(1000);        // 1초 대기
  
  myservo.write(180); // 서보 모터를 180도로 이동
  delay(1000);        // 1초 대기
}