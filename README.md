**About**
Simulating parking garage authentication using RFID cards to authenticate clients. Once authenticated, servo, which acts as gate is opened and closed. SD card stores file data related to users and can seek relevant info in non linear time (mostly O(1)). Will replace SD card files with EDB datbase later. Will be slower, but supports much more functions like find by certain data.

** Current Functionality Implemented **
- RFID.h
- RFID.cpp
- backup-sd.h
- backup-sd.cpp
- Servo open and close via PWM


**Branching Strategy**
Create feat/featurename and then make a PR to merge into main branch. No need of code reviews unless requested by developer who created PR. As long as stuff doesn't conflict, we should just merge.

