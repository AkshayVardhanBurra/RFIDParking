#include "parking.h"

bool hasParkingSpot(const ParkingPermit &permit)
{
  Serial.println("hasParkingSpot(): " + permit.parkingSpot);
  return permit.parkingSpot >= 0 && permit.parkingSpot < NUM_PARKING_SPOTS;
}

Result assignParkingSpot(ParkingPermit &permit)
{
  if (hasParkingSpot(permit))
    return Result::DUPLICATE;

  uint16_t spot;
  Result result = findAvailableParkingSpot(spot);
  if (result != Result::SUCCESS)
    return result;

  // Claim the spot first so it can't be handed out twice.
  result = updateParkingSlot(spot, OCCUPIED);
  if (result != Result::SUCCESS)
    return result;

  ParkingPermit updated = permit;
  updated.parkingSpot = spot;
  updated.timeIn = millis();

  result = updatePermit(updated);
  if (result != Result::SUCCESS)
  {
    // Roll back so the spot isn't leaked.
    updateParkingSlot(spot, EMPTY);
    return result;
  }

  permit = updated;
  return Result::SUCCESS;
}

Result releaseParkingSpot(ParkingPermit &permit)
{
  if (!hasParkingSpot(permit))
    return Result::NOT_FOUND;

  uint16_t spot = permit.parkingSpot;

  // Clear the permit first: if freeing the slot then fails, the worst case is
  // an unused OCCUPIED spot rather than one spot assigned to two permits.
  ParkingPermit updated = permit;
  updated.parkingSpot = NO_PARKING_SPOT;

  Result result = updatePermit(updated);
  if (result != Result::SUCCESS)
    return result;

  permit = updated;
  return updateParkingSlot(spot, EMPTY);
}
