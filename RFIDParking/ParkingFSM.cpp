#include "ParkingFSM.h"

#include "RFID.h"

static ParkingState currentState;

void fsmInit() {
  currentState = ParkingState::Idling;
}

void fsmUpdate() {
  String firstName, lastName = "";
  switch (currentState) {
    case ParkingState::Idling: {
      bool tapStatus = isCardTapped();
      if (tapStatus) {
        currentState = ParkingState::Reading;
        Serial.print("Card detected. UID:");
      }
      break;
    }
    case ParkingState::Reading: {
      firstName = readFirstName();

      if (firstName.length() == 0) {
        Serial.println("An error occurred while reading first name.");
        return;
      }

      lastName = readLastName();

      if (lastName.length() == 0) {
        Serial.println("An error occurred while reading last name.");
        return;
      }

      Serial.println(firstName + ", ");
      Serial.println(lastName);
      break;
    }
    case ParkingState::Authenticating: {
      break;
    }
    case ParkingState::Registering: {
      break;
    }
    case ParkingState::Allocating: {
      break;
    }
    case ParkingState::Passing: {
      break;
    }
    case ParkingState::Releasing: {
      break;
    }
  }
}

ParkingState fsmGetState() {
  return currentState;
}