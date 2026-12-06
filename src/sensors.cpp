#include "sensors.h"
#include "config.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>

static OneWire oneWire(PIN_DS18B20);
static DallasTemperature ds(&oneWire);
static DHT dht(PIN_DHT, DHT22);
static SensorData data;

static uint32_t tRequest = 0, tDht = 0, tDoorChange = 0;
static bool tempPending = false;
static bool doorRaw = false;

void sensorsInit() {
  ds.begin();
  ds.setWaitForConversion(false);   // clé : requestTemperatures() ne bloque plus
  dht.begin();
  pinMode(PIN_DOOR, INPUT_PULLUP);
  pinMode(PIN_LDR, INPUT);
  doorRaw = data.doorOpen = (digitalRead(PIN_DOOR) == HIGH);
}

void sensorsUpdate() {
  const uint32_t now = millis();

  // 1) Porte avec anti-rebond : on valide un changement s'il est stable 50 ms
  bool raw = (digitalRead(PIN_DOOR) == HIGH);
  if (raw != doorRaw) { doorRaw = raw; tDoorChange = now; }
  if (doorRaw != data.doorOpen && now - tDoorChange >= DEBOUNCE_MS)
    data.doorOpen = doorRaw;

  // 2) DS18B20 en deux temps : demande, puis lecture 800 ms plus tard
  if (!tempPending && now - tRequest >= TEMP_PERIOD_MS) {
    ds.requestTemperatures();
    tRequest = now;
    tempPending = true;
  } else if (tempPending && now - tRequest >= TEMP_CONV_MS) {
    float t = ds.getTempCByIndex(0);
    tempPending = false;
    bool ok = (t != DEVICE_DISCONNECTED_C) && t > -55.0f && t < 125.0f;
    data.storageValid = ok;       // mesure incohérente → capteur indisponible
    if (ok) data.tempStorage = t;
  }

  // 3) DHT22 toutes les 2 s (lecture ~5 ms, acceptable)
  if (now - tDht >= DHT_PERIOD_MS) {
    tDht = now;
    float h = dht.readHumidity(), t = dht.readTemperature();
    data.ambientValid = !(isnan(h) || isnan(t));
    if (data.ambientValid) { data.humidity = h; data.tempAmbient = t; }
  }

  // 4) Lumière
  data.lightRaw = analogRead(PIN_LDR);
  data.lightOn = data.lightRaw < LIGHT_THRESHOLD;   // sortie du module LDR inversée : lumière forte = valeur basse
}

const SensorData& sensorsGet() { return data; }