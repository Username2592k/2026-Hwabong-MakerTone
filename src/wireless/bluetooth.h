#pragma once
#include <Arduino.h>
#include "BluetoothSerial.h"
#include "esp_bt_main.h"
#include "esp_bt_device.h"

extern BluetoothSerial SerialBT; 

// 함수 선언
void setupBluetooth(String name);
String readBluetoothMessage();