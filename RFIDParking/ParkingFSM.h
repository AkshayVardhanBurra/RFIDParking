#pragma once

enum class ParkingState {
  Idle,
  Reading,
  Register,
  Allocate,
  Cooldown
};

void fsmInit();

void fsmUpdate();

ParkingState fsmGetState();