#include <SPI.h>
#include <MFRC522.h>
#include <string.h>
#include "RFID.h"
#include "backup-sd-db.h"
#include "db.h"

extern byte firstName[16];
extern byte lastName[16];
bool databaseReady = false;

void savePermitToDatabase()
{
    ParkingPermit permit = {};
    uint8_t uidSize = mfrc522.uid.size;
    if (uidSize > sizeof(permit.uuid))
    {
        uidSize = sizeof(permit.uuid);
    }

    memcpy(permit.uuid, mfrc522.uid.uidByte, uidSize);
    memcpy(permit.firstName, firstName, sizeof(permit.firstName));
    memcpy(permit.lastName, lastName, sizeof(permit.lastName));
    // db.cpp uses parkingSpot as the record index; this demo uses the first record.
    permit.parkingSpot = 0;
    permit.timeIn = millis();
    permit.isGuest = false;

    Result result = writePermit(permit);
    if (result == Result::DUPLICATE)
    {
        result = updatePermit(permit);
    }
    if (result != Result::SUCCESS)
    {
        Serial.println("Failed to write permit to database.");
        return;
    }

    
    updatePermit(permit);
    if (queryByUuid(permit) == Result::SUCCESS)
    {
        Serial.println("Permit database record verified.");
    }
    else
    {
        Serial.println("Failed to read permit from database.");
    }
}

// Data MUST be exactly 16 bytes long (pad with spaces or zeros if shorter) when writing.
byte firstName[16] = {"John            "};
byte lastName[16] = {"Dingle          "};

void setup()
{
    Serial.begin(9600);
    SPI.begin();
    databaseReady = SD.begin(chipSelect);
    if (!databaseReady)
    {
        Serial.println("SD card initialization failed!");
    }
    rfid_init();
    Serial.println("Scan a MIFARE 1K card to write data...");
}

void loop()
{

    // CARD READING LOGIC:
    if (isCardTapped())
    {

        Serial.print("Card detected. UID:");
        for (byte i = 0; i < mfrc522.uid.size; i++)
        {
            Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
            Serial.print(mfrc522.uid.uidByte[i], HEX);
        }

        Serial.println();
        // Write 16 byte data
        writeFirstName(firstName);

        // Write 16 byte data
        writeLastName(lastName);

        // Read first name
        String firstName = readFirstName();
        Serial.println(firstName);

        // Read last name
        String lastName = readLastName();
        Serial.println(lastName);

        if (databaseReady)
        {
            savePermitToDatabase();
        }

        // Reset rfid card
        mfrc522.PICC_HaltA();
        mfrc522.PCD_StopCrypto1();
        delay(1500);
    }
}