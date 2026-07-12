#include <Arduino.h>
#include <wireless/myBluetooth.h>

void handleSerial();

void setup() {
    Serial.begin(115200);
    while (!Serial);
    
    myBluetooth::setupBluetooth("Hwabong-MakerTone-Master", true);
}

void loop() {
    handleSerial();
}

void handleSerial() {
    String message = Serial.readString();
    message.trim();

    if (message == ""){ return; }
    Serial.println(message);

    int firstSpace = message.indexOf(' ');
    String command = "";
    String argument = "";

    if (firstSpace == -1) { // 변수 1개 또는 2개만 가능
        command = message;
    } else {
        command = message.substring(0, firstSpace);
        argument = message.substring(firstSpace + 1);
        argument.trim();
    }

    if (command == "scan"){
        myBluetooth::scanBluetoothDevices(false, 10000);
        return;
    }
    else if (command == "connect"){ 
        if (argument != "") {
            int deviceIndex = argument.toInt();
            myBluetooth::connectBluetooth(deviceIndex); 
        } else {
            Serial.println("Error: Connection index is missing!");
        }
    }
    else {
        myBluetooth::sendBluetoothMessage(message);
        Serial.println("Send Message: " + message);
    }
}