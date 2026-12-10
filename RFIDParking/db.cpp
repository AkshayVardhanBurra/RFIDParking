
#include "db.h"
#include "backup-sd-db.h"
#include <string.h>

// Appends a permit to the end of the file if it doesn't already exist.
Result writePermit(ParkingPermit &permit)
{
  ParkingPermit existing;
  if (readRecordAt(permit.index, existing) &&
      memcmp(permit.uuid, existing.uuid, 4) == 0)
  {
    Serial.println("FOUND A DUPLICATE!");
    writeRecordAt(permit.index, permit);
    return Result::DUPLICATE;
  }

  Serial.println("APPENDING A NEW ONE");
  appendRecord(permit);
  return Result::SUCCESS;
}

// Checks if a parking permit exists in the database.
Result queryByUuid(ParkingPermit &rfidInput)
{
  ParkingPermit existing;
  if (!readRecordAt(rfidInput.index, existing))
  {
    return Result::NOT_FOUND;
  }
  Serial.println(existing.firstName);

  if (memcmp(rfidInput.uuid, existing.uuid, 4) != 0)
  {
    return Result::NOT_FOUND;
  }

  // Hand back the stored record so callers see its persisted state
  // (e.g. the assigned parking spot) rather than what was read off the card.
  rfidInput = existing;
  return Result::SUCCESS;
}

// Will update a parking permit
Result updatePermit(const ParkingPermit &permit)
{
  ParkingPermit existing;
  if (!readRecordAt(permit.index, existing) ||
      memcmp(permit.uuid, existing.uuid, sizeof(existing.uuid)) != 0)
  {
    return Result::NOT_FOUND;
  }

  return writeRecordAt(permit.index, permit) ? Result::SUCCESS : Result::ERROR;
}

static bool garageReady = false;

Result initializeParkingGarage()
{
  if (!garageReady) garageReady = initializeGarageFile();
  return garageReady ? Result::SUCCESS : Result::ERROR;
}

Result printParkingGarage()
{
  File file = openGarageForReading();
  if (!file)
  {
    Serial.print(F("Could not open "));
    Serial.println(garageFilename);
    return Result::ERROR;
  }

  Result result = Result::SUCCESS;
  if (file.size() != NUM_PARKING_SPOTS)
  {
    Serial.print(F("Expected "));
    Serial.print(NUM_PARKING_SPOTS);
    Serial.print(F(" garage bytes, found "));
    Serial.println(file.size());
    result = Result::ERROR;
  }

  Serial.println(F("Garage (. empty, X occupied, ? invalid)"));
  const uint8_t spotsPerRow = 16;
  for (uint16_t spot = 0; spot < NUM_PARKING_SPOTS; ++spot)
  {
    int state = file.read();
    if (state < 0)
    {
      Serial.println();
      Serial.print(F("Could not read spot "));
      Serial.println(spot);
      result = Result::ERROR;
      break;
    }
    if (spot % spotsPerRow == 0)
    {
      Serial.print(spot);
      Serial.print(F(": "));
    }
    if (state == EMPTY) Serial.print('.');
    else if (state == OCCUPIED) Serial.print('X');
    else
    {
      Serial.print('?');
      result = Result::ERROR;
    }
    if ((spot + 1) % spotsPerRow == 0 || spot + 1 == NUM_PARKING_SPOTS)
      Serial.println();
  }
  file.close();
  return result;
}

Result updateParkingSlot(uint16_t spot, uint8_t state)
{
  if (spot >= NUM_PARKING_SPOTS || (state != EMPTY && state != OCCUPIED))
    return Result::INVALID_ARGUMENT;
  if (!garageReady) return Result::ERROR;
  return writeGarageRecordAt(spot, state) ? Result::SUCCESS : Result::ERROR;
}

Result findAvailableParkingSpot(uint16_t &out)
{
  if (!garageReady) return Result::ERROR;
  File file = openGarageForReading();
  if (!file) return Result::ERROR;

  for (uint16_t spot = 0; spot < NUM_PARKING_SPOTS; ++spot)
  {
    int state = file.read();
    if (state == OCCUPIED) continue;
    file.close();
    if (state != EMPTY) return Result::ERROR;
    out = spot;
    return Result::SUCCESS;
  }
  file.close();
  return Result::FULL;
}
