
// Peripherals Used: HC-05 Bluetooth
// HC-05 Pins: Serial1 pins 18 and 19

#include <Arduino.h>
#include "ServoController.h"

#define BT Serial1

void bluetooth_init()
{
    BT.begin(9600);
}

void sendServoCommand(int state)
{
    if (state == OPEN)
    {
        BT.write('1');
        Serial.println("Open command sent");
    }
    else if (state == CLOSED)
    {
        BT.write('0');
        Serial.println("Close command sent");
    }
}
