#include <Arduino.h>
#include "config.h"
#include "sensors.h"
#include "controller.h"
#include "alarm.h"
#include "display.h"

static uint32_t tLog = 0;

void setup() {
  Serial.begin(115200);
  sensorsInit();
  controllerInit();
  alarmInit();
  displayInit();
}

void loop() {
  sensorsUpdate();                               // 1. Acquisition
  controllerUpdate(sensorsGet());                // 2. Décision
  alarmUpdate(controllerStatus());               // 3. Sorties
  displayUpdate(sensorsGet(), controllerStatus());// 4. Affichage

  if (millis() - tLog >= LOG_PERIOD_MS) {        // 5. Journal série
    tLog = millis();
    const SensorData& s = sensorsGet();
    const SystemStatus& st = controllerStatus();
    Serial.printf("[%lus] Ts=%.1f Ta=%.1f H=%.0f Porte=%s(%lus) Lum=%d%s Etat=%s Cool=%d Causes=%u\n",
      millis()/1000, s.tempStorage, s.tempAmbient, s.humidity,
      s.doorOpen ? "OUV" : "FER", st.doorOpenMs/1000, s.lightRaw,
      st.lightWarning ? " (!lum)" : "",
      stateName(st.state), st.cooling, st.causes);
  }
}