// 1번 모터 제어 핀
const int EN_CH_A = A0;   // 1번 모터 인에이블 (전류 감지/에러)
const int INA_CH_A = 7;   // 1번 모터 제어 방향 A
const int INB_CH_A = 8;   // 1번 모터 제어 방향 B
const int PWM_CH_A = 5;   // 1번 모터 속도 제어 (PWM)

// 2번 모터 제어 핀
const int EN_CH_B = A1;   // 2번 모터 인에이블
const int INA_CH_B = 4;   // 2번 모터 제어 방향 A
const int INB_CH_B = 9;   // 2번 모터 제어 방향 B
const int PWM_CH_B = 6;   // 2번 모터 속도 제어 (PWM)

void setup() {
  // 모든 제어 핀을 출력(OUTPUT)으로 설정
  pinMode(INA_CH_A, OUTPUT);
  pinMode(INB_CH_A, OUTPUT);
  pinMode(PWM_CH_A, OUTPUT);
  
  pinMode(INA_CH_B, OUTPUT);
  pinMode(INB_CH_B, OUTPUT);
  pinMode(PWM_CH_B, OUTPUT);
  
  // 엔코더/인에이블 핀을 HIGH로 해주어야 드라이버가 동작합니다.
  pinMode(EN_CH_A, OUTPUT);
  digitalWrite(EN_CH_A, HIGH);
  pinMode(EN_CH_B, OUTPUT);
  digitalWrite(EN_CH_B, HIGH);
}

void loop() {
  // ----- 1단계: 두 모터 모두 전진 (속도: 150) -----
  moveMotorA(1, 150); // 1번 모터 시계방향(정회전)
  moveMotorB(1, 150); // 2번 모터 시계방향(정회전)
  delay(2000);        // 2초 유지

  // ----- 2단계: 모터 정지 -----
  stopMotors();
  delay(1000);        // 1초 정지

  // ----- 3단계: 두 모터 모두 후진 (속도: 200) -----
  moveMotorA(2, 200); // 1번 모터 반시계방향(역회전)
  moveMotorB(2, 200); // 2번 모터 반시계방향(역회전)
  delay(2000);        // 2초 유지

  // ----- 4단계: 모터 정지 -----
  stopMotors();
  delay(1000);        // 1초 정지
}

// [1번 모터 제어 함수] 방향(1:정회전, 2:역회전), 속도(0~255)
void moveMotorA(int direction, int speed) {
  if (direction == 1) {
    digitalWrite(INA_CH_A, HIGH);
    digitalWrite(INB_CH_A, LOW);
  } else if (direction == 2) {
    digitalWrite(INA_CH_A, LOW);
    digitalWrite(INB_CH_A, HIGH);
  }
  analogWrite(PWM_CH_A, speed);
}

// [2번 모터 제어 함수] 방향(1:정회전, 2:역회전), 속도(0~255)
void moveMotorB(int direction, int speed) {
  if (direction == 1) {
    digitalWrite(INA_CH_B, HIGH);
    digitalWrite(INB_CH_B, LOW);
  } else if (direction == 2) {
    digitalWrite(INA_CH_B, LOW);
    digitalWrite(INB_CH_B, HIGH);
  }
  analogWrite(PWM_CH_B, speed);
}

// [모터 정지 함수]
void stopMotors() {
  digitalWrite(INA_CH_A, LOW);
  digitalWrite(INB_CH_A, LOW);
  analogWrite(PWM_CH_A, 0);
  
  digitalWrite(INA_CH_B, LOW);
  digitalWrite(INB_CH_B, LOW);
  analogWrite(PWM_CH_B, 0);
}