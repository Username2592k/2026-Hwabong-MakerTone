#include <SPI.h>
#include <LoRa.h>

#define SS 10
#define RST 9
#define DI0 2

void setup() {
  Serial.begin(9600);
  while (!Serial);
  LoRa.setPins(SS, RST, DI0);

  if (!LoRa.begin(920E6)) { // 한국 주파수 (920~923MHz)
    Serial.println("LoRa 초기화 실패");
    while (1);
  }
  Serial.println("LoRa 초기화 성공");
}

void loop() {
  Serial.println("메시지 전송: Hello, LoRa!");
  LoRa.beginPacket();
  LoRa.print("Hello, LoRa!");
  LoRa.endPacket();
  delay(5000);
}