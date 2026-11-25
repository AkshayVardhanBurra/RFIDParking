#pragma once

enum class ParkingState {
  Idle,            // Waiting for interaction from a user. The default state.
  Reading,         // Reading a user's RFID card.
  Authenticating,  // Checking validity of credentials from user's RFID.
  Register,        // Registering a new user.
  Allocate,        // Allocating a user their parking spot.
  Cooldown,        // Waiting period where the gate is physically being opened and the user is passing through.
};

void fsmInit();

void fsmUpdate();

ParkingState fsmGetState();
