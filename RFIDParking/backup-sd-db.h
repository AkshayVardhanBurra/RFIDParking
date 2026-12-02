#ifndef PARKING_PERMIT_H
#define PARKING_PERMIT_H

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include "pinDefines.h"

// SD card configuration
extern const int chipSelect = SD_CHIP_SELECT;
extern const char* const filename = "clients.bin";

// Parking permit data structure
struct ParkingPermit {
    uint8_t uuid[10];
    char firstName[16];
    char lastName[16];
    uint16_t parkingSpot;
    uint32_t timeIn;
    uint32_t timeOut;
};

// Function declarations
void appendRecord(const ParkingPermit& data);

bool readRecordAt(size_t index, ParkingPermit& data);

bool writeRecordAt(size_t index, const ParkingPermit& data);

void SD_Init();

void SD_TestCode();

#endif // PARKING_PERMIT_H