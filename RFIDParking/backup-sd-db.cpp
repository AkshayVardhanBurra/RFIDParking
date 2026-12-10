#include <SPI.h>
#include <SD.h>
#include "backup-sd-db.h"

const int chipSelect = SD_CHIP_SELECT;
const char* const filename = "doom.bin";

void appendRecord(ParkingPermit& data) {
  File file = SD.open(filename, FILE_WRITE);
  Serial.println("ENTERED APPEND!");
  if (file) {
    
    // FILE_WRITE positions the cursor at the end of the file
    int next_index = file.size() / sizeof(ParkingPermit);
    Serial.println(file.size());
    data.index = next_index;
    file.write((const uint8_t*)&data, sizeof(ParkingPermit));
    file.close();
    Serial.println("WAS ABLE TO WRITE!");
    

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

bool initializeGarageFile() {
  File file = SD.open(garageFilename, O_RDWR | O_CREAT);
  if (!file) return false;

  uint32_t size = file.size();
  if (size < NUM_PARKING_SPOTS && file.seek(size)) {
    // Resume an interrupted initialization without overwriting occupied slots.
    while (size < NUM_PARKING_SPOTS && file.write((uint8_t)EMPTY) == 1) {
      ++size;
    }
  }
  file.close();
  return size == NUM_PARKING_SPOTS;
}

File openGarageForReading() {
  return SD.open(garageFilename, FILE_READ);
}

bool writeGarageRecordAt(uint16_t spot, uint8_t state) {
  File file = SD.open(garageFilename, O_RDWR);
  if (!file) return false;
  bool written = file.seek(spot) && file.write(state) == 1;
  file.close();
  return written;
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

//After testing, pls format the SD card cuz there will be junk data
void SD_TestCode(){
    //     // Append 3 records (indices 0, 1, 2)
    // appendRecord(ParkingPermit{{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A}, "Alice", "Smith", 101, 1701500000, 1701503600});
    // appendRecord(ParkingPermit{{0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A}, "Bob", "Jones", 204, 1701501200, 1701507200});
    // appendRecord(ParkingPermit{{0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A}, "Charlie", "Brown", 305, 1701502400, 0});
    //   // Seek and read record at index 1 ("Bedroom")
    //   ParkingPermit rec;
    //   if (readRecordAt(1, rec)) {
    //     Serial.print("Index 1 label: ");
    //     Serial.println(String(rec.firstName));
    //   }

    //   // Seek and overwrite record at index 1 in place
    //   ParkingPermit updated = {{0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A}, "Donkey", "Kong", 305, 1701502400, 0};
    //   if (writeRecordAt(1, updated)) {
    //     if (readRecordAt(1, rec)) {
    //       Serial.print("Updated index 1 label: ");
    //       Serial.println(String(rec.firstName));
    //     }
    //   }

}








