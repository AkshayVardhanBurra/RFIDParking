#pragma once

enum class ParkingState {
  Idle,
  Register,
  Allocate,
  Waiting
};

void fsmInit(void);

void fsmUpdate(void);

ParkingState fsmGetState(void);