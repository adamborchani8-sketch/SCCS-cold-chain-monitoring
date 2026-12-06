#pragma once
#include <Arduino.h>

// ---- Broches ----
constexpr uint8_t PIN_DS18B20  = 4;
constexpr uint8_t PIN_DHT      = 15;
constexpr uint8_t PIN_DOOR     = 27;
constexpr uint8_t PIN_LDR      = 34;
constexpr uint8_t PIN_RELAY    = 26;
constexpr uint8_t PIN_LED_COOL = 25;
constexpr uint8_t PIN_LED_OK   = 32;
constexpr uint8_t PIN_LED_ALARM= 33;
constexpr uint8_t PIN_BUZZER   = 18;
constexpr uint8_t PIN_SDA      = 21;
constexpr uint8_t PIN_SCL      = 22;

// ---- Seuils (paramètres du scénario, pas des limites universelles) ----
constexpr float TEMP_ALARM_ON  = 8.0f;
constexpr float TEMP_ALARM_OFF = 7.0f;
constexpr float TEMP_COOL_ON   = 5.0f;
constexpr float TEMP_COOL_OFF  = 3.0f;
constexpr int   LIGHT_THRESHOLD = 2000;   // 0..4095 ; valeur < seuil = lumière détectée (module LDR Wokwi inversé)

// ---- Temporisations (ms) ----
constexpr uint32_t DOOR_TIMEOUT_MS   = 30000;
constexpr uint32_t DEBOUNCE_MS       = 50;
constexpr uint32_t TEMP_PERIOD_MS    = 1000;
constexpr uint32_t TEMP_CONV_MS      = 800;   // conversion DS18B20 12 bits ~750 ms
constexpr uint32_t DHT_PERIOD_MS     = 2000;  // le DHT22 impose >= 2 s
constexpr uint32_t DISPLAY_PERIOD_MS = 500;
constexpr uint32_t LOG_PERIOD_MS     = 1000;
constexpr uint32_t STARTUP_GRACE_MS  = 3000;  // pas de fausse alarme capteur au démarrage