#include "db.h"
#include "backup-sd-db.h"
#include <string.h>

//Appends a permit to the end of the file if it doesn't already exist.
Result writePermit(const ParkingPermit& permit) {
  ParkingPermit existing;
  if (readRecordAt(permit.parkingSpot, existing) &&
      memcmp(permit.uuid, existing.uuid, sizeof(existing.uuid)) == 0) {
    return Result::DUPLICATE;
  }

  return writeRecordAt(permit.parkingSpot, permit) ? Result::SUCCESS : Result::ERROR;
}

//Checks if a parking permit exists in the database.
Result queryByUuid(ParkingPermit& rfidInput) {
  ParkingPermit existing;
  if (!readRecordAt(rfidInput.parkingSpot, existing)) {
    return Result::NOT_FOUND;
  }
  Serial.println(existing.firstName);

  return memcmp(rfidInput.uuid, existing.uuid, sizeof(existing.uuid)) == 0
             ? Result::SUCCESS
             : Result::NOT_FOUND;
}

//Will update a parking permit
Result updatePermit(const ParkingPermit& permit) {
  ParkingPermit existing;
  if (!readRecordAt(permit.parkingSpot, existing) ||
      memcmp(permit.uuid, existing.uuid, sizeof(existing.uuid)) != 0) {
    return Result::NOT_FOUND;
  }

  return writeRecordAt(permit.parkingSpot, permit) ? Result::SUCCESS : Result::ERROR;
}

