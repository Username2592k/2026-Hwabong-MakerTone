#include "myLora.h"

void setup(){
    Serial.begin(115200);
    while (!Serial);
    setupLora();
}

void loop(){
    delay(50);
    String message = readLoraMessage();
    
    if (message != ""){
        Serial.println(message);
    }
}