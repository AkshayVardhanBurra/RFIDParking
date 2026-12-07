#pragma once

namespace fsm {

enum class State {
  Idling,          // Waiting for interaction from a user. The default state.
  Reading,         // Reading a user's RFID card.
  Authenticating,  // Checking validity of credentials from user's RFID.
  Registering,     // Registering a new user.
  Allocating,      // Allocating a user their parking spot.
  Passing,         // Waiting period where the gate is physically being opened and the user is passing through.
  Releasing,       // Freeing the user's parking spot as they exit.
};

void init();

void update();

State getState();
}  // namespace fsm
