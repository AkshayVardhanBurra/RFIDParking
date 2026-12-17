#include "db.h"
#include <SPI.h>
#include <SD.h>
#include <EDB.h>
#include <string.h>

namespace {
const char FILE_NAME[] = "PERMITS.DB";
const unsigned long DB_BYTES = 65536UL;
File file;
bool ioError = false;

// EDB requires seek-based access. Its callbacks cannot return errors.
void writeBytes(unsigned long address, const byte *data, unsigned int size) {
  if (!file || !file.seek(address) || file.write(data, size) != size)
    ioError = true;
}
void readBytes(unsigned long address, byte *data, unsigned int size) {
  if (!file || !file.seek(address)) {
    ioError = true;
    memset(data, 0, size);
    return;
  }
  int count = file.read(data, size);
  if (count != (int)size) {
    ioError = true;
    if (count < 0) count = 0;
    memset(data + count, 0, size - (unsigned int)count);
  }
}
EDB permitStorage(&writeBytes, &readBytes);

bool valid(const ParkingPermit &p) {
  return p.firstName[0] && p.lastName[0] &&
         memchr(p.firstName, 0, sizeof(p.firstName)) &&
         memchr(p.lastName, 0, sizeof(p.lastName));
}
} // namespace

PermitDatabase permitDB;

bool PermitDatabase::begin(uint8_t cs) {
  ready_ = false;
  if (!SD.begin(cs)) return false;
  bool fresh = !SD.exists(FILE_NAME);
  file = SD.open(FILE_NAME, O_READ | O_WRITE | O_CREAT); // No FILE_WRITE/O_APPEND
  if (!file) return false;

  ioError = false;
  EDB_Status status = fresh ? permitStorage.create(0, DB_BYTES, sizeof(ParkingPermit))
                            : permitStorage.open(0);
  EDB_Header header = {};
  bool layoutOK = file.seek(0) &&
      file.read((byte *)&header, sizeof(header)) == (int)sizeof(header) &&
      header.rec_size == sizeof(ParkingPermit);
  if (status != EDB_OK || ioError || !layoutOK) {
    file.close();
    return false;
  }
  ready_ = true;
  return true;
}

bool PermitDatabase::readAt(unsigned long number, ParkingPermit &out) {
  if (!ready_) return false;
  ioError = false;
  if (permitStorage.readRec(number, EDB_REC out) != EDB_OK || ioError || !valid(out)) {
    ready_ = false;
    return false;
  }
  return true;
}

long PermitDatabase::find(const uint8_t uuid[16], ParkingPermit &out) {
  if (!ready_ || !uuid) return -1;
  for (unsigned long n = 1; n <= permitStorage.count(); ++n) {
    if (!readAt(n, out)) return -1;
    if (memcmp(out.uuid, uuid, 16) == 0) return (long)n;
  }
  return 0;
}

bool PermitDatabase::queryByUuid(const uint8_t uuid[16], ParkingPermit &out) {
  return find(uuid, out) > 0;
}

bool PermitDatabase::writePermit(const ParkingPermit &permit) {
  if (!ready_ || !valid(permit)) return false;
  ParkingPermit record = {};
  if (find(permit.uuid, record) != 0 || permitStorage.count() >= permitStorage.limit())
    return false; // Duplicate UUID, read error, or full database

  ParkingPermit copy = permit;
  ioError = false;
  if (permitStorage.appendRec(EDB_REC copy) != EDB_OK || ioError) {
    if (ioError) ready_ = false;
    return false;
  }
  file.flush();
  if (!readAt(permitStorage.count(), record) || memcmp(&copy, &record, sizeof(copy))) {
    ready_ = false;
    return false;
  }
  return true;
}

bool PermitDatabase::updatePermit(const ParkingPermit &permit) {
  if (!ready_ || !valid(permit)) return false;
  ParkingPermit record = {};
  long number = find(permit.uuid, record);
  if (number <= 0) return false;

  ParkingPermit copy = permit;
  ioError = false;
  if (permitStorage.updateRec((unsigned long)number, EDB_REC copy) != EDB_OK || ioError) {
    if (ioError) ready_ = false;
    return false;
  }
  file.flush();
  if (!readAt((unsigned long)number, record) ||
      memcmp(&copy, &record, sizeof(copy))) {
    ready_ = false;
    return false;
  }
  return true;
}
