#include "RFID.h"
#include "pinDefines.h"


MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;

byte firstNameBlock = 4;  // Safe data block in Sector 1
byte lastNameBlock = 5;
byte parkingSpotBlock = 6;
byte permitIndexBlock = 10;

void rfid_init() {
  mfrc522.PCD_Init();

  // Prepare the default factory security key (0xFFFFFFFFFFFF)
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }

  Serial.println("THE RFID IS INITIALIZED!");
}

// Returns true if successfully written. Returns false if error occurs
bool writeFirstName(char firstName[16]) {
  MFRC522::StatusCode status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, firstNameBlock, &key, &(mfrc522.uid));

  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return false;
  }
  status = mfrc522.MIFARE_Write(firstNameBlock, firstName, 16);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    mfrc522.PICC_HaltA();       // Reset card state
    mfrc522.PCD_StopCrypto1();  // Stop encryption on reader
    return false;
  } else {
    Serial.println("Success! Data written to block.");
    return true;
  }
}

// Returns true if successfully written. Returns false if error occurs
bool writeLastName(char lastName[16]) {
  MFRC522::StatusCode status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, lastNameBlock, &key, &(mfrc522.uid));

  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return false;
  }
  status = mfrc522.MIFARE_Write(lastNameBlock, lastName, 16);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    mfrc522.PICC_HaltA();       // Reset card state
    mfrc522.PCD_StopCrypto1();  // Stop encryption on reader
    return false;
  } else {
    Serial.println("Success! Data written to block.");
    return true;
  }
}


bool writeParkingSpot(int parkingSpot) {
  MFRC522::StatusCode status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, parkingSpotBlock, &key, &(mfrc522.uid));

  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return false;
  }
  byte parkingBlock[16];
  memcpy(parkingBlock, &parkingSpot, 4);
  status = mfrc522.MIFARE_Write(lastNameBlock, parkingBlock, 16);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    mfrc522.PICC_HaltA();       // Reset card state
    mfrc522.PCD_StopCrypto1();  // Stop encryption on reader
    return false;
  } else {
    Serial.println("Success! Data written to block.");
    return true;
  }
}
// Returns empty string if error happens while reading.
String readFirstName() {
  char buffer[18];
  byte bufferSize = sizeof(buffer);

  mfrc522.PCD_Authenticate(
    MFRC522::PICC_CMD_MF_AUTH_KEY_A,
    firstNameBlock,
    &key,
    &(mfrc522.uid)
);
  MFRC522::StatusCode status = mfrc522.MIFARE_Read(firstNameBlock, buffer, &bufferSize);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Read failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return "";
  }
  // Overwrite index 16 (the first CRC byte) with a null terminator
  buffer[16] = '\0';

  // Cast to (char*) so String() reads it as text
  String result = String((char*)buffer);

  // Optional: removes the trailing spaces from "John            "
  result.trim();

  return result;
}

// Returns empty string if error happens while reading.
String readLastName() {
  char buffer[18];
  byte bufferSize = sizeof(buffer);

  mfrc522.PCD_Authenticate(
    MFRC522::PICC_CMD_MF_AUTH_KEY_A,
    lastNameBlock,
    &key,
    &(mfrc522.uid)
);
  MFRC522::StatusCode status = mfrc522.MIFARE_Read(lastNameBlock, buffer, &bufferSize);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Read failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return "";
  }

  // Overwrite index 16 (the first CRC byte) with a null terminator
  buffer[16] = '\0';

  // Cast to (char*) so String() reads it as text
  String result = String((char*)buffer);

  // Optional: removes the trailing spaces from "John            "
  result.trim();

  return result;
}

int getParkingSpot(){
  char buffer[18];
  byte bufferSize = sizeof(buffer);

  mfrc522.PCD_Authenticate(
    MFRC522::PICC_CMD_MF_AUTH_KEY_A,
    parkingSpotBlock,
    &key,
    &(mfrc522.uid)
);

  MFRC522::StatusCode status = mfrc522.MIFARE_Read(parkingSpotBlock, buffer, &bufferSize);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Read failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return "";
  }


  uint32_t result;
  //Copy 4 bytes into result
  memcpy(&result, &buffer[0], 4);

  return (int)result;
}

uint8_t isCardTapped() {
  return mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial();
}

bool writePermitIndex(int permitIndex) {
  MFRC522::StatusCode status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, permitIndexBlock, &key, &(mfrc522.uid));

  while (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, permitIndexBlock, &key, &(mfrc522.uid));
  
  }
  byte permitBlock[16];
  memcpy(permitBlock, &permitIndex, 4);
  status = mfrc522.MIFARE_Write(permitIndexBlock, permitBlock, 16);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    return false;
  } else {
    Serial.println("Success! Data written to block.");
    return true;
  }
}

int getPermitIndex() {
  char buffer[18];
  byte bufferSize = sizeof(buffer);
  MFRC522::StatusCode status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, permitIndexBlock, &key, &(mfrc522.uid));

  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return -1;
  }

  status = mfrc522.MIFARE_Read(permitIndexBlock, buffer, &bufferSize);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Read failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return -1;
  }

  uint32_t result;
  memcpy(&result, &buffer[0], 4);

  return (int)result;
}

// pass in the target output. a lot of the time that will just be Serial, but makes it easier to adapt for screens etc. later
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