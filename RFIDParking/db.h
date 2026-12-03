#ifndef PARKING_DATABASE_H
#define PARKING_DATABASE_H

#include <Arduino.h>

// Parking garage configuration
#define NUM_PARKING_SPOTS 20
#define EMPTY 0
#define OCCUPIED 1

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
    uint8_t uuid[10];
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
Result writePermit(const ParkingPermit &permit);

// Retrieve a parking permit by UUID
Result queryByUuid(ParkingPermit &rfidInput);

// Update an existing parking permit by UUID
Result updatePermit(const ParkingPermit &permit);


// -------- Parking Garage Database -------- //

// // Read occupancy using the parking spot's record ID
// Result readParkingSlot(uint16_t spot, uint8_t &out);

// // Update parking spot occupancy (0 or 1)
// Result updateParkingSlot(uint16_t spot, uint8_t state);

// // Find the first available parking spot
// Result findAvailableParkingSpot(uint16_t &out);

#endif