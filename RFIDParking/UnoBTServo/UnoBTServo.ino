// Peripherals used: HC-05 Bluetooth and Servo
// HC-05 BT Pins: Connected to Serial pins 0 and 1 
// Servo Pins: Pin 9
#include <Servo.h>

#define BT Serial
#define SERVO_PIN 9

// Pulse widths in microseconds
#define PULSE_MIN 500
#define PULSE_MID 1500
#define PULSE_MAX 2500

Servo gateServo;

void setup()
{
    BT.begin(9600);

    gateServo.attach(SERVO_PIN, PULSE_MIN, PULSE_MAX);
    gateServo.writeMicroseconds(PULSE_MIN);
}

void loop()
{
    if (BT.available() > 0)
    {
        char command = BT.read();

        if (command == '1')
        {
            gateServo.writeMicroseconds(PULSE_MID);
        }
        else if (command == '0')
        {
            gateServo.writeMicroseconds(PULSE_MIN);
        }
    }
}
