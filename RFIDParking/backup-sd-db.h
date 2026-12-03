#ifndef PARKING_PERMIT_H
#define PARKING_PERMIT_H

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include "pinDefines.h"
#include "db.h"

// SD card configuration
extern const int chipSelect;
extern const char* const filename;

// Parking permit data structure

// Function declarations
void appendRecord(const ParkingPermit& data);

bool readRecordAt(size_t index, ParkingPermit& data);

bool writeRecordAt(size_t index, const ParkingPermit& data);

void SD_Init();

void SD_TestCode();

#endif // PARKING_PERMIT_H