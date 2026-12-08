#ifndef PARKING_PERMIT_H
#define PARKING_PERMIT_H

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include "pinDefines.h"


#include "db.h"


// SD card configuration
extern const int chipSelect;
extern const char garageFilename[];
extern const char* const filename;

// Parking permit data structure



// Function declarations
void appendRecord(ParkingPermit& data);

bool readRecordAt(size_t index, ParkingPermit& data);

bool writeRecordAt(size_t index, const ParkingPermit& data);

bool initializeGarageFile();
File openGarageForReading();
bool writeGarageRecordAt(uint16_t spot, uint8_t state);

void SD_Init();

void SD_TestCode();

#endif // PARKING_PERMIT_H