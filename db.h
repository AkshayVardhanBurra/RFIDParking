#ifndef CSS427_DB_H
#define CSS427_DB_H

#include <Arduino.h>

// Permanent EDB record; 66 bytes with packing on Mega and other targets.
#pragma pack(push, 1)
struct ParkingPermit {
  uint8_t uuid[16];
  char firstName[20];
  char lastName[20];
  uint16_t parkingSpot;
  uint32_t timeIn;
  uint32_t timeOut;
};
#pragma pack(pop)
static_assert(sizeof(ParkingPermit) == 66, "Unexpected permit layout");

class PermitDatabase {
public:
  bool begin(uint8_t sdChipSelect);                 // SD setup, then EDB open/create
  bool writePermit(const ParkingPermit &permit);    // Insert a complete struct
  bool queryByUuid(const uint8_t uuid[16], ParkingPermit &out); // Read by UUID
  bool updatePermit(const ParkingPermit &permit);   // Update by UUID
  bool isReady() const { return ready_; }

private:
  bool ready_ = false;
  bool readAt(unsigned long number, ParkingPermit &out);
  long find(const uint8_t uuid[16], ParkingPermit &out); // >0 found, 0 missing, -1 error
};

extern PermitDatabase permitDB;
#endif
