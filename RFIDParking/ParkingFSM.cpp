#include "ParkingFSM.h"

#include "RFID.h"

static fsm::State currentState;

void fsm::init() {
  currentState = fsm::State::Idling;
}

void fsm::update() {
  String firstName;
  String lastName;
  switch (currentState) {
    case State::Idling: {
      bool tapStatus = isCardTapped();
      if (tapStatus) {
        currentState = State::Reading;
        Serial.print("Card detected. UID:");
      }
      break;
    }
    case State::Reading: {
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
    case State::Authenticating: {
      break;
    }
    case State::Registering: {
      break;
    }
    case State::Allocating: {
      break;
    }
    case State::Passing: {
      break;
    }
    case State::Releasing: {
      break;
    }
  }
}

fsm::State fsm::getState() {
  return currentState;
}
