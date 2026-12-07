
#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#define OPEN 1
#define CLOSED 0

void bluetooth_init();
void sendServoCommand(int state);

#endif
