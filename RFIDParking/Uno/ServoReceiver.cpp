
#include <Arduino.h>
#include <Servo.h>
#include "ServoReceiver.h"

#define BT Serial
#define SERVO_PIN 9

// Pulse widths in microseconds
#define PULSE_MIN 500
#define PULSE_MAX 2500
#define PULSE_MID 1500

static Servo gateServo;

void servo_init()
{
    BT.begin(9600);

    gateServo.attach(SERVO_PIN, PULSE_MIN, PULSE_MAX);

    closeServo();
}

void openServo()
{
    gateServo.writeMicroseconds(PULSE_MID);
}

void closeServo()
{
    gateServo.writeMicroseconds(PULSE_MIN);
}

void receiveServoCommand()
{
    if (BT.available() > 0)
    {
        char command = BT.read();

        if (command == '1')
        {
            openServo();
        }
        else if (command == '0')
        {
            closeServo();
        }
    }
}
