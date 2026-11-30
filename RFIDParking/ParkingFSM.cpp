#include "ParkingFSM.h"

#include "CardUid.h"
#include "RFID.h"
#include "db.h"

namespace {
fsm::State currentState;

// User context carried between state changes
CardUid currentUid;  // read from RFID card
String firstName;    // read from RFID card
String lastName;     // read from RFID card
db::Permit permit;   // permit is retrieved from database
}  // namespace

void fsm::init() {
  currentState = State::Idling;
}

void fsm::update() {
  switch (currentState) {
    case State::Idling: {
      bool tapStatus = isCardTapped();
      if (tapStatus) {
        currentState = State::Reading;  // Move to Reading when RFID tap detected
      }
      break;
    }
    case State::Reading: {
      // TODO: Add a hardcoded Uid check for, i.e., entering admin mode
      currentUid = readUid();

      if (currentUid.size == 0) {
        Serial.println("An error occurred while reading UID.");
        currentState = State::Idling;  // Reset to Idling when error occurs during Reading
        return;
      }

      firstName = readFirstName();

      if (firstName.length() == 0) {
        Serial.println("An error occurred while reading first name.");
        currentState = State::Idling;  // Reset to Idling when error occurs during Reading
        return;
      }

      lastName = readLastName();

      if (lastName.length() == 0) {
        Serial.println("An error occurred while reading last name.");
        currentState = State::Idling;  // Reset to Idling when error occurs during Reading
        return;
      }

      Serial.print("UID: ");
      printUid(Serial, currentUid);
      Serial.println("\n" + firstName + ", ");
      Serial.println(lastName);
      // TODO: if the reading goes fine but the user is a guest should this transition to Registering?
      currentState = State::Authenticating;  // Reading was successful! Transition to Authenticating
      break;
    }
    case State::Authenticating: {
      db::Result result = db::findByUid(currentUid, permit);

      switch (result) {
        case db::Result::Ok: {
          Serial.println("Authenticated successfully! [given, from database]: ");
          printUid(Serial, currentUid);
          Serial.print(" == ");
          printUid(Serial, permit.uid);
          Serial.println();

          currentState = State::Allocating;  // Authentication was successful! Transition to parking spot Allocating.
          break;
        }
        case db::Result::NotFound: {
          Serial.println("User not found in database. Transitioning to Registering new guest...");
          currentState = State::Registering;  // User not found in database. Transitioning to Registering new guest.
          break;
        }
        default: {
          Serial.println("An error occurred while authenticating by UID.");
          currentState = State::Idling;  // Something went wrong/unexpected. Transition back to Idling.
          break;
        }
      }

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
