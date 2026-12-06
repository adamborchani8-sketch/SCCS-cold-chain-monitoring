#include "alarm.h"
#include "config.h"

void alarmInit() {
  const uint8_t outs[] = {PIN_RELAY, PIN_LED_COOL, PIN_LED_OK, PIN_LED_ALARM, PIN_BUZZER};
  for (uint8_t p : outs) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
}

void alarmUpdate(const SystemStatus& st) {
  // Refroidissement simulé (relais = compresseur virtuel, pas de vraie puissance)
  digitalWrite(PIN_RELAY, st.cooling);
  digitalWrite(PIN_LED_COOL, st.cooling);

  const bool alarm = (st.state == SysState::ALARM);
  digitalWrite(PIN_LED_OK, !alarm);

  // Clignotement sans delay() : l'état dépend de l'horloge
  const bool blink = ((millis() / 250) % 2) == 0;     // 2 Hz
  digitalWrite(PIN_LED_ALARM, alarm && blink);
  digitalWrite(PIN_BUZZER,    alarm && blink);        // bips intermittents
}