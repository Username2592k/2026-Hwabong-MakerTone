#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <LoRa.h>
#include <config/pinConfig.h>

void setupLora();
String readLoraMessage();
void sendLoraMessage(String message);