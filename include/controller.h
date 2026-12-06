#pragma once
#include <Arduino.h>
#include "sensors.h"

enum class SysState : uint8_t { NORMAL, COOLING, DOOR_OPEN, ALARM };

enum AlarmCause : uint8_t {
  CAUSE_NONE = 0, CAUSE_TEMP = 1, CAUSE_DOOR = 2, CAUSE_SENSOR = 4
};

struct SystemStatus {
  SysState state = SysState::NORMAL;
  bool cooling = false;
  uint8_t causes = CAUSE_NONE;   // masque de bits
  uint32_t doorOpenMs = 0;
  bool lightWarning = false;
};

void controllerInit();
void controllerUpdate(const SensorData& s);
const SystemStatus& controllerStatus();
const char* stateName(SysState s);