#include "bluetooth.h"

BluetoothSerial SerialBT; 

void setupBluetooth(String name) {
  if (!SerialBT.begin(name)) {
    Serial.println("블루투스 초기화 실패!");
    return;
  }

  Serial.println("블루투스 장치가 시작되었습니다");
  
  Serial.println("장치 이름: " + name);
  const uint8_t* point = esp_bt_dev_get_address();
  Serial.print("내 블루투스 MAC 주소: ");
  for (int i = 0; i < 6; i++) {
    char str[3];
    sprintf(str, "%02X", point[i]);
    Serial.print(str);
    if (i < 5) Serial.print(":");
  }
  Serial.println();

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