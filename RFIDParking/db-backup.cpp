#include "RFID.h"
#include "db-backup.h"
#include "backup-sd-db.h"
#include "string.h"

// TODO(Dharaneesh + Adam): real EDB/SD implementation. Signatures must match db.h.

db::Result db::init() {
  SD_Init();
  return Result::Ok;
}

db::Result db::findByUid(int parkingSDIndex, uint8_t scannedUid[10], ParkingPermit& out) {
  bool success = readRecordAt(parkingSDIndex, out);
  if(memcmp(out.uuid, scannedUid) == 0 && scannedUid == out.uuid){
    return Result::Ok;
  }else{
    return Result::NotFound;
  }
}

db::Result db::addPermit(const ParkingPermit& permit) {
  bool success = appendRecord(permit);
  if(success){
    return Result::Ok;
  }else{
    return Result::Error;
  }
}

// TODO: PUT PRIVATE DB HELPER METHODS HERE. uidEquals(...)?
namespace {}
