#include "ParkingFSM.h"

#include "RFID.h"

static ParkingState currentState;

void fsmInit() {
  currentState = ParkingState::Idle;
}

void fsmUpdate() {
  switch (currentState) {
    case ParkingState::Idle: {
      bool tapStatus = isCardTapped();
      if (tapStatus) {
        currentState = ParkingState::Reading;
        Serial.print("Card detected. UID:");
      }
      break;
    }
    case ParkingState::Reading: {
      for (byte i = 0; i < mfrc522.uid.size; i++) {
        Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
        Serial.print(mfrc522.uid.uidByte[i], HEX);
      }
      byte buffer[18];
      byte bufferSize = sizeof(buffer);
      String firstName = readFirstName();
      Serial.println(firstName);
      String lastName = readLastName();
      Serial.println(lastName);
      break;
    }
    case ParkingState::Authenticating: {
      break;
    }
    case ParkingState::Register: {
      break;
    }
    case ParkingState::Allocate: {
      break;
    }
    case ParkingState::Cooldown: {
      break;
    }
  }
}

ParkingState fsmGetState() {
  return currentState;
}