#ifndef PARKING_DATABASE_H
#define PARKING_DATABASE_H

#include <Arduino.h>

// Parking garage configuration
#define NUM_PARKING_SPOTS 255
#define EMPTY 0
#define OCCUPIED 1
#define NO_PARKING_SPOT -1 // ParkingPermit.parkingSpot value when not parked

// Database operation results
enum class Result : uint8_t
{
    SUCCESS,
    NOT_FOUND,
    DUPLICATE,
    FULL,
    INVALID_ARGUMENT,
    ERROR
};

// Parking permit database record
struct ParkingPermit
{
    uint8_t uuid[16];
    char firstName[16];
    char lastName[16];
    int parkingSpot;
    int index;
    uint32_t timeIn;
    bool isGuest;
};

// Initialize SD card and both EDB databases
Result database_init(uint8_t csPin);

// -------- Parking Permit Database -------- //

// Insert a complete parking permit
Result writePermit(ParkingPermit &permit);

// Retrieve a parking permit by UUID. On SUCCESS, rfidInput is overwritten
// with the stored record.
Result queryByUuid(ParkingPermit &rfidInput);

// Update an existing parking permit by UUID
Result updatePermit(const ParkingPermit &permit);

// -------- Parking Garage Database -------- //

Result initializeParkingGarage();

// Print the saved occupancy map to Serial, with the first spot of each row labeled.
Result printParkingGarage();

// Update parking spot occupancy (0 or 1)
Result updateParkingSlot(uint16_t spot, uint8_t state);

// Find the first available parking spot
Result findAvailableParkingSpot(uint16_t &out);

#endif
