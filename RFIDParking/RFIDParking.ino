#include <SPI.h>
#include <MFRC522.h>
#include <string.h>
#include "RFID.h"
#include "backup-sd-db.h"
#include "ServoController.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "db.h"
#include "backup-sd-db.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#include "db.h"
#include "parking.h"

const char garageFilename[] = "garage.bin"; // Arduino SD uses 8.3 filenames.

extern byte firstName[16];
extern byte lastName[16];
bool databaseReady = false;
bool adminMode = false;
const byte ADMIN_UID[4] = {0x90, 0x44, 0x4F, 0x12};
bool isGuest = false;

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
    display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
    display.clearDisplay();
    displayTextAtOrigin(display, "Please scan card!");
    Serial.println("Scan a MIFARE 1K card to write data...");
    Serial.println(F("Send g to print the garage."));
}

void displayTextAtOrigin(Adafruit_SSD1306 &display, const char *text)
{
    display.clearDisplay();  // Clear the screen buffer
    display.setTextSize(1);  // Set text scale (1 = 6x8 pixels per char)
    display.setCursor(0, 0); // Set cursor to top-left corner (0, 0)
    display.setTextColor(SSD1306_WHITE);
    display.print(text); // Write text to the buffer
    display.display();   // Push buffer to the physical OLED screen
}

void GetScannedPermit(ParkingPermit &permit)
{

    memset(&permit, 0, sizeof(ParkingPermit));

    memcpy(permit.uuid, mfrc522.uid.uidByte,
           10);

    permit.isGuest = false;
    permit.parkingSpot = NO_PARKING_SPOT;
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
    if (memcmp(permit.uuid, ADMIN_UID, 4) == 0)
    {
        adminMode = false;
        Serial.println("ADMIN MODE DISABLED");
        displayTextAtOrigin(display, "Admin Mode Disabled!");

        mfrc522.PICC_HaltA();
        mfrc522.PCD_StopCrypto1();
        return;
    }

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

    if (!shouldRetry)
    {
        // Re-registering a card frees any spot it was holding; new permits
        // always start out unparked.
        ParkingPermit existing = permit;
        if (queryByUuid(existing) == Result::SUCCESS && hasParkingSpot(existing))
        {
            releaseParkingSpot(existing);
        }
        permit.parkingSpot = NO_PARKING_SPOT;
        strcpy(permit.firstName, firstName);
        strcpy(permit.lastName, lastName);
        Serial.println("Guest? (Y/N)");
        while (!Serial.available())
        {
        }
        permit.isGuest = Serial.read() == 'y';
        printParkingPermit(permit);
        Serial.println("WRITING INDEX.....");
        writePermit(permit);
        writePermitIndex(permit.index);

        Serial.println("WROTE PERMIT! HERE IS WHAT I WROTE");
        ParkingPermit temp;
        readRecordAt(permit.index, temp);
        printParkingPermit(permit);
        isGuest = false;
    }
    else
    {
        Serial.println("Retry card!");
        shouldRetry = false;
    }
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    delay(1500);
}

long lastOpened = 0;
const long openTime = 3;
bool opened = false;

void openGate()
{
    sendServoCommand(OPEN);
    Serial.println("GATE IS OPEN");
    opened = true;
    lastOpened = millis();
}

// Authorized scan: assign a spot on the way in, release it on the way out.
void handleAuthorizedPermit(ParkingPermit &permit)
{
    char msg[72];

    if (hasParkingSpot(permit))
    {
        const int spot = permit.parkingSpot;
        const uint32_t timeIn = permit.timeIn;
        const uint32_t timeOut = millis();
        Result result = releaseParkingSpot(permit);
        if (result == Result::SUCCESS)
        {
            Serial.print(F("Released spot "));
            Serial.println(spot);
            if (permit.isGuest)
            {
                const uint32_t elapsedMillis = timeOut - timeIn;
                const unsigned long seconds = elapsedMillis / 1000;
                const unsigned long feeCents = calculateGuestFeeCents(elapsedMillis);
                snprintf(msg, sizeof(msg),
                         "Goodbye!\nFreed spot %d\nStay: %luh %02lum %02lus\nAmount due $%lu.%02lu",
                         spot, seconds / 3600, seconds / 60 % 60, seconds % 60,
                         feeCents / 100, feeCents % 100);
            }
            else
            {
                snprintf(msg, sizeof(msg), "Goodbye!\nFreed spot %d", spot);
            }
            displayTextAtOrigin(display, msg);
            openGate();
        }
        else
        {
            Serial.println(F("Failed to release parking spot"));
            displayTextAtOrigin(display, "Error releasing spot");
        }
        return;
    }

    Result result = assignParkingSpot(permit);
    if (result == Result::SUCCESS)
    {
        Serial.print(F("Assigned spot "));
        Serial.println(permit.parkingSpot);
        snprintf(msg, sizeof(msg), "Welcome!\nPark in spot %d", permit.parkingSpot);
        displayTextAtOrigin(display, msg);
        openGate();
    }
    else if (result == Result::FULL)
    {
        Serial.println(F("Garage full"));
        displayTextAtOrigin(display, "Garage full!");
    }
    else
    {
        Serial.println(F("Failed to assign parking spot"));
        displayTextAtOrigin(display, "Error assigning spot");
    }
}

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

    Serial.print("Scanned UID (first 4 bytes): ");

    for (int i = 0; i < 4; i++)
    {
        if (permit.uuid[i] < 0x10)
            Serial.print("0");

        Serial.print(permit.uuid[i], HEX);
        Serial.print(" ");
    }

    Serial.println();

    if (memcmp(permit.uuid, ADMIN_UID, 4) == 0)
    {
        adminMode = true;
        Serial.println("ADMIN MODE ENABLED");
        displayTextAtOrigin(display, "Admin Mode Enabled!");

        mfrc522.PICC_HaltA();
        mfrc522.PCD_StopCrypto1();
        return;
    }

    if (!shouldRetry)
    {
        if (databaseReady)
        {
            if (queryByUuid(permit) == Result::SUCCESS)
            {
                Serial.println("authorized");
                handleAuthorizedPermit(permit);
                printParkingPermit(permit);
            }
            else
            {
                Serial.println("unAuthorized");
                displayTextAtOrigin(display, "Unauthorized!");
            }
        }
    }
    else
    {
        Serial.println("SHOULD retry!");
        displayTextAtOrigin(display, "Please retry scanning!");
        shouldRetry = false;
    }

    // Reset rfid card
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    delay(1500);
}

void loop()
{
    if (Serial.available() && Serial.read() == 'g')
    {
        printParkingGarage();
    }

    // CARD READING LOGIC:


    if (isCardTapped())
    {
        Serial.println("THE CARD WAS TAPPED!");
        if (adminMode)
        {
            superMode();
        }
        else
        {
            regularMode();
        }
    }

    if (opened && ((millis() - lastOpened) >= (openTime * 1000)))
    {
        sendServoCommand(CLOSED);
        Serial.println("GATE IS CLOSING");
        displayTextAtOrigin(display, "Please scan card!");
        opened = false;
    }
}
