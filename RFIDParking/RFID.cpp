
#include "RFID.h"
#include "pinDefines.h"

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;

byte firstNameBlock = 4;
byte lastNameBlock = 5;
byte parkingSpotBlock = 6;
byte permitIndexBlock = 10;
bool shouldRetry = false;

// -------------------- INITIALIZATION --------------------

void rfid_init() {
    mfrc522.PCD_Init();

    // Default factory key: 0xFFFFFFFFFFFF
    for (byte i = 0; i < 6; i++) {
        key.keyByte[i] = 0xFF;
    }

    Serial.println("THE RFID IS INITIALIZED!");
}


// -------------------- AUTHENTICATION --------------------

bool authenticateBlock(byte block) {
    MFRC522::StatusCode status;
    int retryCount = 0;
    while (retryCount <= 20) {
        status = mfrc522.PCD_Authenticate(
            MFRC522::PICC_CMD_MF_AUTH_KEY_A,
            block,
            &key,
            &(mfrc522.uid)
        );

        if (status == MFRC522::STATUS_OK) {
            return true;
        }

        Serial.print("Authentication failed: ");
        Serial.println(mfrc522.GetStatusCodeName(status));
        retryCount += 1;
        delay(50);
    }
    shouldRetry = true;
    return false;
}


// -------------------- READ / WRITE HELPERS --------------------

bool authenticateAndRead(byte block, byte* buffer) {
    byte bufferSize = 18;

    while (shouldRetry == false) {
        if (!authenticateBlock(block)) {
            continue;
        }

        if(shouldRetry){
          break;
        }

        MFRC522::StatusCode status = mfrc522.MIFARE_Read(
            block,
            buffer,
            &bufferSize
        );

        if (status == MFRC522::STATUS_OK) {
            return true;
        }

        Serial.print("Read failed: ");
        Serial.println(mfrc522.GetStatusCodeName(status));

        delay(50);
    }
}


bool authenticateAndWrite(byte block, byte* data) {
    while (shouldRetry == false) {
        if (!authenticateBlock(block)) {
            continue;
        }

        if(shouldRetry){
          break;
        }

        MFRC522::StatusCode status = mfrc522.MIFARE_Write(
            block,
            data,
            16
        );

        if (status == MFRC522::STATUS_OK) {
            Serial.println("Success! Data written to block.");
            return true;
        }

        Serial.print("Write failed: ");
        Serial.println(mfrc522.GetStatusCodeName(status));

        delay(50);
    }
}


// -------------------- WRITE FUNCTIONS --------------------

bool writeFirstName(char firstName[16]) {
    byte data[16] = {0};
    memcpy(data, firstName, 16);

    return authenticateAndWrite(firstNameBlock, data);
}


bool writeLastName(char lastName[16]) {
    byte data[16] = {0};
    memcpy(data, lastName, 16);

    return authenticateAndWrite(lastNameBlock, data);
}


bool writeParkingSpot(int parkingSpot) {
    byte data[16] = {0};

    memcpy(data, &parkingSpot, sizeof(parkingSpot));

    return authenticateAndWrite(parkingSpotBlock, data);
}


bool writePermitIndex(int permitIndex) {
    byte data[16] = {0};

    memcpy(data, &permitIndex, sizeof(permitIndex));

    return authenticateAndWrite(permitIndexBlock, data);
}


// -------------------- READ FUNCTIONS --------------------

String readFirstName() {
    byte buffer[18];

    authenticateAndRead(firstNameBlock, buffer);

    buffer[16] = '\0';

    String result = String((char*)buffer);
    result.trim();

    return result;
}


String readLastName() {
    byte buffer[18];

    authenticateAndRead(lastNameBlock, buffer);

    buffer[16] = '\0';

    String result = String((char*)buffer);
    result.trim();

    return result;
}


int getParkingSpot() {
    byte buffer[18];

    authenticateAndRead(parkingSpotBlock, buffer);

    uint32_t result;
    memcpy(&result, buffer, 4);

    return (int)result;
}


int getPermitIndex() {
    byte buffer[18];

    authenticateAndRead(permitIndexBlock, buffer);

    uint32_t result;
    memcpy(&result, buffer, 4);

    return (int)result;
}


// -------------------- CARD DETECTION --------------------

uint8_t isCardTapped() {
    return mfrc522.PICC_IsNewCardPresent() &&
           mfrc522.PICC_ReadCardSerial();
}


// -------------------- UTILITY FUNCTIONS --------------------

void printUid(Print& out, const CardUid& uid) {
    for (uint8_t i = 0; i < uid.size; i++) {
        out.print(uid.bytes[i] < 0x10 ? " 0" : " ");
        out.print(uid.bytes[i], HEX);
    }
}


void stopRFID() {
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
}
