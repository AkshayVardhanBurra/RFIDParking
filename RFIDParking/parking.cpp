#include "parking.h"

uint32_t calculateGuestFeeCents(uint32_t elapsedMillis)
{
  // calculate guest fee which is prorated.
  constexpr uint32_t hourlyRateCents = 500;
  constexpr uint32_t millisPerHour = 3600000UL;
  const uint64_t scaledFee = static_cast<uint64_t>(elapsedMillis) * hourlyRateCents;

  return (scaledFee + millisPerHour / 2) / millisPerHour;
}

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
  updated.timeIn = 0;

  Result result = updatePermit(updated);
  if (result != Result::SUCCESS)
    return result;

  permit = updated;
  return updateParkingSlot(spot, EMPTY);
}
