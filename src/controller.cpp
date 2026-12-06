#include "controller.h"
#include "config.h"

static SystemStatus st;
static bool tempAlarm = false;
static bool doorPrev = false;
static uint32_t doorSince = 0;

void controllerInit() { st = SystemStatus(); }

void controllerUpdate(const SensorData& s) {
  const uint32_t now = millis();
  const bool sensorFault = !s.storageValid && now > STARTUP_GRACE_MS;

  // --- Hystérésis température ---
  if (s.storageValid) {
    const float t = s.tempStorage;
    if (!tempAlarm && t > TEMP_ALARM_ON)       tempAlarm = true;
    else if (tempAlarm && t < TEMP_ALARM_OFF)  tempAlarm = false;

    if (!st.cooling && t >= TEMP_COOL_ON)      st.cooling = true;
    else if (st.cooling && t <= TEMP_COOL_OFF) st.cooling = false;
  } else if (sensorFault) {
    st.cooling = true;   // mode sécurité : sans mesure, on refroidit
  }

  // --- Chronomètre porte (non bloquant) ---
  if (s.doorOpen) {
    if (!doorPrev) { doorSince = now; doorPrev = true; }
    st.doorOpenMs = now - doorSince;
  } else {
    doorPrev = false;
    st.doorOpenMs = 0;
  }
  const bool doorAlarm = s.doorOpen && st.doorOpenMs >= DOOR_TIMEOUT_MS;

  // --- Causes d'alarme ---
  st.causes = CAUSE_NONE;
  if (tempAlarm)   st.causes |= CAUSE_TEMP;
  if (doorAlarm)   st.causes |= CAUSE_DOOR;
  if (sensorFault) st.causes |= CAUSE_SENSOR;

  // --- Avertissement : lumière alors que la porte est fermée ---
  st.lightWarning = s.lightOn && !s.doorOpen;

  // --- États par priorité ---
  if (st.causes)         st.state = SysState::ALARM;
  else if (s.doorOpen)   st.state = SysState::DOOR_OPEN;
  else if (st.cooling)   st.state = SysState::COOLING;
  else                   st.state = SysState::NORMAL;
}

const SystemStatus& controllerStatus() { return st; }

const char* stateName(SysState s) {
  switch (s) {
    case SysState::NORMAL:    return "NORMAL";
    case SysState::COOLING:   return "COOLING";
    case SysState::DOOR_OPEN: return "DOOR_OPEN";
    case SysState::ALARM:     return "ALARM";
  }
  return "?";
}