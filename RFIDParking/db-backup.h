#pragma once
#include "RFID.h"
#include "db-backup.h"
#include "backup-sd-db.h"


namespace db {

struct Permit {
  CardUid uid;
  char firstName[17];  // first/last are null-terminated, so the RFID card block size of 16 chars + 1 null-terminator = 17 bytes
  char lastName[17];
};

// Represents results of DB operations. If we just return this enum everywhere it's easy to check if op gives back Result::Ok or db::Result::Ok
enum class Result {
  Ok,
  NotFound,
  Duplicate,
  Full,
  Error
};

Result init();
Result findByUid(int parkingSDIndex, uint8_t scannedUid[10], ParkingPermit& out);
Result addPermit(const ParkingPermit& permit);

}  // namespace db
