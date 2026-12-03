#include <SPI.h>
#include <MFRC522.h>
#include <string.h>
#include "RFID.h"
#include "backup-sd-db.h"
#include "db.h"
#include "test_data.h"

extern byte firstName[16];
extern byte lastName[16];
bool databaseReady = false;



// Data MUST be exactly 16 bytes long (pad with spaces or zeros if shorter) when writing.
byte firstName[16] = {"John           "};
byte lastName[16] = {"Dingle         "};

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
    fillSDCard();
    Serial.println("Scan a MIFARE 1K card to write data...");
}


void GetScannedPermit(ParkingPermit &permit){

        // writeFirstName(firstName);

        // // Write 16 byte data
        // writeLastName(lastName);

        String fName = readFirstName();
        String lName = readLastName();
        memcpy(permit.uuid, mfrc522.uid.uidByte, 10);
        fName.toCharArray(permit.firstName, 16);
        lName.toCharArray(permit.lastName, 16);
        permit.isGuest = false;
        permit.timeIn = millis();
        permit.parkingSpot = getParkingSpot();
       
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

        //Fill temporary permit with information from scanned card.
        ParkingPermit permit;
        GetScannedPermit(permit);        

        if (databaseReady)
        {
            if (queryByUuid(permit) == Result::SUCCESS)
            {
                Serial.println("authorized");
            }
            else
            {
                Serial.println("unauthorized");
            }
        }

        // Reset rfid card
        mfrc522.PICC_HaltA();
        mfrc522.PCD_StopCrypto1();
        delay(1500);
    }
}
