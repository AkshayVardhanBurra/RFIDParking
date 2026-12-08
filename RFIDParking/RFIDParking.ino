#include <SPI.h>
#include <MFRC522.h>
#include <string.h>
#include "RFID.h"
#include "backup-sd-db.h"
#include "ServoController.h"

#include "db.h"

const char garageFilename[] = "parkinggarage.bin";

extern byte firstName[16];
extern byte lastName[16];
bool databaseReady = false;
bool adminMode = false;

// i

// Data MUST be exactly 16 bytes long (pad with spaces or zeros if shorter) when writing.
byte firstName[16] = {"John           "};
byte lastName[16] = {"Dingle         "};

void setup()
{
    bluetooth_init();
    Serial.begin(9600);
    SPI.begin();
    databaseReady = SD.begin(chipSelect);
    if (!databaseReady)
    {
        Serial.println("SD card initialization failed!");
    }
    else if (initializeParkingGarage() != Result::SUCCESS)
    {
        Serial.println(F("Parking garage initialization failed!"));
    }
    rfid_init();

    Serial.println("Scan a MIFARE 1K card to write data...");
}

void GetScannedPermit(ParkingPermit &permit)
{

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
    permit.index = getPermitIndex();
}

void printParkingPermit(const ParkingPermit &permit)
{
    Serial.println(F("--- Parking Permit ---"));

    // Print 10-byte UUID in hex
    Serial.print(F("UUID:         "));
    for (uint8_t i = 0; i < sizeof(permit.uuid); i++)
    {
        if (permit.uuid[i] < 0x10)
        {
            Serial.print('0');
        }
        Serial.print(permit.uuid[i], HEX);
        if (i < sizeof(permit.uuid) - 1)
        {
            Serial.print(' ');
        }
    }
    Serial.println();

    // Safely print 16-byte char buffers (handles missing null-terminators)
    char nameBuf[17];

    memcpy(nameBuf, permit.firstName, 16);
    nameBuf[16] = '\0';
    Serial.print(F("First Name:   "));
    Serial.println(nameBuf);

    memcpy(nameBuf, permit.lastName, 16);
    nameBuf[16] = '\0';
    Serial.print(F("Last Name:    "));
    Serial.println(nameBuf);

    Serial.print(F("Parking Spot: "));
    Serial.println(permit.parkingSpot);

    Serial.print(F("Index:        "));
    Serial.println(permit.index);

    Serial.print(F("Time In:      "));
    Serial.println(permit.timeIn);

    Serial.print(F("Guest:        "));
    Serial.println(permit.isGuest ? F("Yes") : F("No"));

    Serial.println(F("----------------------"));
}

void superMode()
{
    ParkingPermit permit;
    GetScannedPermit(permit);
    writePermit(permit);
    printParkingPermit(permit);
    Serial.println("WRITING INDEX.....");
    writePermitIndex(permit.index);
    Serial.println("WROTE PERMIT!");
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    delay(1500);
}

long lastOpened = 0;
const long openTime = 3;
bool opened = false;
void regularMode()
{

    Serial.print("Card detected. UID:");
    for (byte i = 0; i < mfrc522.uid.size; i++)
    {
        Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
        Serial.print(mfrc522.uid.uidByte[i], HEX);
    }

    Serial.println();
    // Write 16 byte data

    // Fill temporary permit with information from scanned card.
    ParkingPermit permit;
    GetScannedPermit(permit);
    printParkingPermit(permit);
    if (databaseReady)
    {
        if (queryByUuid(permit) == Result::SUCCESS)
        {
            Serial.println("authorized");
            sendServoCommand(OPEN);
            Serial.println("GATE IS OPEN");
            opened = true;
            lastOpened = millis();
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

void loop()
{

    // CARD READING LOGIC:
    if (isCardTapped())
    {
        Serial.println("THE CARD WAS TAPPED!");
        if (adminMode)
        {
            Serial.println("In superuser mode:");
            superMode();
        }
        else
        {
            regularMode();
        }
    }

    if(opened && ((millis() - lastOpened) >= (openTime * 1000))){
        sendServoCommand(CLOSED);
        Serial.println("GATE IS CLOSING");
        opened = false;
    }
}
