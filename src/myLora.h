#pragma once
#include <Arduino.h>

void setupLora();
String readLoraMessage();
String sendLoraMessage(String message);