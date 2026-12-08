#include <SPI.h>
#include <MFRC522.h>
#include <string.h>
#include "RFID.h"
#include "backup-sd-db.h"
#include "ServoController.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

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
    display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
    display.clearDisplay();
    displayTextAtOrigin(display, "Please scan card!");
    Serial.println("Scan a MIFARE 1K card to write data...");
}

void displayTextAtOrigin(Adafruit_SSD1306 &display, const char* text) {
  display.clearDisplay();              // Clear the screen buffer
  display.setTextSize(1);       // Set text scale (1 = 6x8 pixels per char)
  display.setCursor(0, 0);             // Set cursor to top-left corner (0, 0)
    display.setTextColor(SSD1306_WHITE);
  display.print(text);                 // Write text to the buffer
  display.display();                   // Push buffer to the physical OLED screen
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
    if(!shouldRetry){
        writePermit(permit);
        printParkingPermit(permit);
        Serial.println("WRITING INDEX.....");
        writePermitIndex(permit.index);
        Serial.println("WROTE PERMIT!");
    }else{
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

    if(!shouldRetry){
    if (databaseReady)
    {
        if (queryByUuid(permit) == Result::SUCCESS)
        {
            Serial.println("authorized");
            displayTextAtOrigin(display, "Authorized!");
            sendServoCommand(OPEN);
            Serial.println("GATE IS OPEN");
            opened = true;
            lastOpened = millis();
        }
        else
        {
            Serial.println("unAuthorized");
            displayTextAtOrigin(display, "Unauthorized!");
        }
    }}else{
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
        displayTextAtOrigin(display, "Please scan card!");
        opened = false;
    }
}
