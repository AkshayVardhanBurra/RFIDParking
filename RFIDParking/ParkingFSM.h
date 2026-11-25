#pragma once

enum class ParkingState {
  Idle,
  Register,
  Allocate,
  Waiting
};

void fsmInit();

void fsmUpdate();

ParkingState fsmGetState();