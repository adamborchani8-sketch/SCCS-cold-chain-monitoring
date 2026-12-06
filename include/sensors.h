#pragma once
#include <Arduino.h>

struct SensorData {
  float tempStorage = 0;   // DS18B20
  bool  storageValid = false;
  float tempAmbient = 0;   // DHT22
  float humidity = 0;
  bool  ambientValid = false;
  bool  doorOpen = false;  // après anti-rebond
  int   lightRaw = 0;
  bool  lightOn = false;
};

void sensorsInit();
void sensorsUpdate();                 // non bloquant, appelé à chaque loop()
const SensorData& sensorsGet();