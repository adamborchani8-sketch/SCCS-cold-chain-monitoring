#include "display.h"
#include "config.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(0x27, 16, 2);
static uint32_t tLast = 0;

void displayInit() {
  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.init();
  lcd.backlight();
  lcd.print("S.C.C.S. demarrage");
}

void displayUpdate(const SensorData& s, const SystemStatus& st) {
  if (millis() - tLast < DISPLAY_PERIOD_MS) return;   // rafraîchissement périodique
  tLast = millis();

  char l1[17], l2[17], txt[24];

  // Ligne 1 : Ts = stockage, Ta = ambiante
  if (s.storageValid) snprintf(l1, sizeof(l1), "Ts:%5.1f Ta:%4.1f", s.tempStorage, s.tempAmbient);
  else                snprintf(l1, sizeof(l1), "Ts: ERR  Ta:%4.1f", s.tempAmbient);

  // Ligne 2 : état + cause
  switch (st.state) {
    case SysState::ALARM:
      strcpy(txt, "ALM");
      if (st.causes & CAUSE_TEMP)   strcat(txt, " TMP");
      if (st.causes & CAUSE_DOOR)   strcat(txt, " DOOR");
      if (st.causes & CAUSE_SENSOR) strcat(txt, " SNS");
      break;
    case SysState::DOOR_OPEN:
      snprintf(txt, sizeof(txt), "PORTE OUV. %lus", st.doorOpenMs / 1000);
      break;
    case SysState::COOLING: strcpy(txt, "REFROIDISSEMENT"); break;
    default:                strcpy(txt, "NORMAL  H:");  // complété ci-dessous
      snprintf(txt, sizeof(txt), "NORMAL  H:%2.0f%%", s.humidity);
  }
  snprintf(l2, sizeof(l2), "%-16s", txt);   // complète avec des espaces (pas de lcd.clear() → pas de scintillement)

  lcd.setCursor(0, 0); lcd.print(l1);
  lcd.setCursor(0, 1); lcd.print(l2);
}