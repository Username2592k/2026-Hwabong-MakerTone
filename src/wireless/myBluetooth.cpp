#include "myBluetooth.h"

namespace myBluetooth{
  BluetoothSerial SerialBT; 

  BTAddress discoveredAddresses[20];
  String discoveredNames[20];

  void setupBluetooth(String name, bool isMasterMode) {
    if (!SerialBT.begin(name, isMasterMode)) {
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
  }

  bool isSerialConnected(){
    return SerialBT.hasClient();
  }

  String readBluetoothMessage() {
    if (SerialBT.available()) {
      return SerialBT.readString(); 
    }
    return "";
  }

  void sendBluetoothMessage(String message){
    SerialBT.println(message);
  }

  void scanBluetoothDevices(bool skipEmpty, int timeout, int maxDevices) {
    Serial.println("\n--- 블루투스 장치 검색 시작 ---");

    BTScanResults* pResults = SerialBT.discover(timeout);

    if (!pResults) {
      Serial.println("블루투스 스캔 실패. begin()에서 마스터 모드(true)로 초기화했는지 확인하세요.");
      return;
    }

    int detectedDeviceCount = pResults->getCount();

    if (detectedDeviceCount == 0) {
      Serial.println("검색된 블루투스 장치가 없습니다. 대상 기기가 검색 가능 상태인지 확인하세요.");
      return;
    }

    int storeCount = 0; // 실제 저장된 개수 (배열 인덱스용)

    for (int i = 0; i < detectedDeviceCount && storeCount < maxDevices; i++) {
      BTAdvertisedDevice* pDevice = pResults->getDevice(i);
      BTAddress address = pDevice->getAddress();
      String name = pDevice->getName().c_str();

      if (name.length() == 0) {
        if (skipEmpty) { continue; }
        name = "알 수 없는 장치";
      }

      Serial.printf("[%d] %s (%s)\n", storeCount, name.c_str(), address.toString().c_str());

      discoveredAddresses[storeCount] = address;
      discoveredNames[storeCount] = name;
      storeCount++;
    }
  }

  void connectBluetooth(int index){
    bool success = SerialBT.connect(discoveredAddresses[index]);
    Serial.println("Connected: " + success ? "True" : "False");
  }
}