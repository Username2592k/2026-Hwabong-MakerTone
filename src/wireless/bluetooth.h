#pragma once
#include <Arduino.h>
#include "BluetoothSerial.h"

extern BluetoothSerial SerialBT; 

// 함수 선언
void setupBluetooth(String name);
String readBluetoothMessage();