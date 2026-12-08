

#include <MFRC522.h>
#include <SPI.h>

#include "CardUid.h"

extern MFRC522 mfrc522;
extern MFRC522::MIFARE_Key key;

extern byte firstNameBlock;  // Safe data block in Sector 1
extern byte lastNameBlock;
extern byte parkingSpotBlock;
extern bool shouldRetry;

void rfid_init();

bool writeFirstName(char firstName[16]);

bool writeLastName(char lastName[16]);

String readFirstName();

String readLastName();

int getParkingSpot();

int getPermitIndex();

bool writePermitIndex(int permitIndex);

CardUid readUid();

uint8_t isCardTapped();

void printUid(Print& out, const CardUid& uid);

void stopRFID();