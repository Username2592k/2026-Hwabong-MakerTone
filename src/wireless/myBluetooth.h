#pragma once
#include <Arduino.h>
#include "BluetoothSerial.h"
#include "esp_bt_main.h"
#include "esp_bt_device.h"
#include <config/pinConfig.h>

namespace myBluetooth {
    extern BluetoothSerial SerialBT; 
    extern BTAddress discoveredAddresses[20];
    extern String discoveredNames[20];

    // 함수 선언
    void setupBluetooth(String name, bool isMasterMode = false);
    String readBluetoothMessage();
    void sendBluetoothMessage(String message);

    void scanBluetoothDevices(bool skipEmpty = true, int timeout = 10000, int maxDevices = 20);
    void connectBluetooth(int index);
}