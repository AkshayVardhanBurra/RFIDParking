#ifndef PARKING_H
#define PARKING_H

#include "db.h"

// High-level parking spot logic built on top of db.h.
// The permit record on the SD card is the source of truth for which spot a
// permit holds; the garage file tracks which spots are occupied.

// True if the permit currently holds a valid parking spot.
bool hasParkingSpot(const ParkingPermit &permit);

// Calculates prorated fee for guest parking
uint32_t calculateGuestFeeCents(uint32_t elapsedMillis);

// Find a free spot, mark it OCCUPIED, and save it (plus timeIn) to the permit.
// permit must be the stored record (as returned by queryByUuid).
// Returns FULL if no spot is free, DUPLICATE if the permit already holds one.
Result assignParkingSpot(ParkingPermit &permit);

// Clear the permit's spot and mark that spot EMPTY in the garage.
// Returns NOT_FOUND if the permit doesn't hold a spot.
Result releaseParkingSpot(ParkingPermit &permit);

#endif
