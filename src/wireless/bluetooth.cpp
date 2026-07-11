#include "bluetooth.h"

BluetoothSerial SerialBT; 

void setupBluetooth(String name) {
  if (!SerialBT.begin(name)) {
    Serial.println("블루투스 초기화 실패!");
    return;
  }

  Serial.println("블루투스 장치가 시작되었습니다");
  Serial.println("장치 이름: " + name);

  while (!SerialBT.hasClient()) {
    delay(100);
  }

  Serial.println("\n스마트폰과 블루투스 연결 완료!");
}

String readBluetoothMessage() {
  if (SerialBT.available()) {
    return SerialBT.readString(); 
  }
  return "";
}