
#include "ServoController.h"
// all Mega Code goes here.
void setup()
{
    Serial.begin(9600);
    bluetooth_init();

    Serial.println("Bluetooth Servo Controller");
    Serial.println("Enter 1 to open or 0 to close");
}

void loop()
{
    // Test code that can be removed. Takes open and close commands from serial monitor.
    if (Serial.available() > 0)
    {
        char command = Serial.read();

        if (command == '1')
        {
            sendServoCommand(OPEN);
        }
        else if (command == '0')
        {
            sendServoCommand(CLOSED);
        }
    }
}
