#include <SPI.h>
#include <SD.h>
#include "backup-sd-db.h"

const int chipSelect = SD_CHIP_SELECT;
const char* const filename = "clients1.bin";

void appendRecord(const ParkingPermit& data) {
  File file = SD.open(filename, FILE_WRITE);
  if (file) {
    // FILE_WRITE positions the cursor at the end of the file
    file.write((const uint8_t*)&data, sizeof(ParkingPermit));
    file.close();
  }
}

bool readRecordAt(size_t index, ParkingPermit& data) {
  uint32_t offset = (uint32_t)index * sizeof(ParkingPermit);

  File file = SD.open(filename, FILE_READ);
  if (!file) return false;

  // Ensure the full struct exists starting at this offset
  if (offset + sizeof(ParkingPermit) > file.size()) {
    file.close();
    return false;
  }

  if (!file.seek(offset)) {
    file.close();
    return false;
  }

  int bytesRead = file.read((uint8_t*)&data, sizeof(ParkingPermit));
  file.close();
  return (bytesRead == sizeof(ParkingPermit));
}

//Use this to update a person's fields
bool writeRecordAt(size_t index, const ParkingPermit& data) {
  uint32_t offset = (uint32_t)index * sizeof(ParkingPermit);

  // open in read and write mode along with file creation automatically
  File file = SD.open(filename, O_RDWR | O_CREAT);
  if (!file) return false;

  // Optional: guard against sparse gaps past the current end of file
  if (offset > file.size()) {
    file.close();
    return false;
  }

  if (!file.seek(offset)) {
    file.close();
    return false;
  }

  size_t bytesWritten = file.write((const uint8_t*)&data, sizeof(ParkingPermit));
  file.close();
  return (bytesWritten == sizeof(ParkingPermit));
}

void SD_Init(){
  if (!SD.begin(chipSelect)) {
    Serial.println("SD card initialization failed!");
    return;
  }

  // Start fresh for this demo
  if (SD.exists(filename)) {
    SD.remove(filename);
  }
}

