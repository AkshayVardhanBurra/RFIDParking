<<<<<<< HEAD
// #include "db.h"

// // TODO(Dharaneesh + Adam): real EDB/SD implementation. Signatures must match db.h.

// db::Result db::init() {
//   return Result::Ok;
// }

// db::Result db::findByUid(const CardUid& uid, Permit& out) {
//   return Result::NotFound;
// }

// db::Result db::addPermit(const Permit& permit) {
//   return Result::Ok;
// }

// // TODO: PUT PRIVATE DB HELPER METHODS HERE. uidEquals(...)?
// namespace {}
=======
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

>>>>>>> 2fb9f2436717b67ea104ac5073a3b86578c5664b
