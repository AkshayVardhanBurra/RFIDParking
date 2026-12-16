**About**
Simulating parking garage authentication using RFID cards to authenticate clients. Once authenticated, servo, which acts as gate is opened and closed. SD card stores file data related to users and can seek relevant info in non linear time (mostly O(1)). 

Parking Garage Behaviors:
- Admin Mode
  * New tenants can be registered
- Gated Access using RFID Cards
  * 1 Permit = 1 Tenant
  * Guest Keycards
- Automatic Parking Spot Assignment & Release
- Bluetooth Controlled Gate
- Tenants can view status messages on an OLED when entering or leaving garage
- Guest Parking Fee on Exit

**Branching Strategy**
Create feat/featurename and then make a PR to merge into main branch. No need of code reviews unless requested by developer who created PR. As long as stuff doesn't conflict, we should just merge.

