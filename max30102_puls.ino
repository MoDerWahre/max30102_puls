// Puls- und Sauerstoffsättigungsmessung (SpO2) mit MAX30102 am ESP32
// Verkabelung: VIN -> 3V3, GND -> GND, SDA -> D21, SCL -> D22
// Bibliothek: SparkFun MAX3010x Pulse and Proximity Sensor Library
// Serieller Monitor: 9600 Baud
//
// Basiert auf Example8_SPO2 der SparkFun-Bibliothek (Maxim-Algorithmus).
// Kein Medizingerät – die Werte sind nur Richtwerte.

#include <Wire.h>
#include "MAX30105.h"
#include "spo2_algorithm.h"

MAX30105 particleSensor;

const int32_t BUFFER_LEN = 100;   // 100 Samples = 4 s bei 25 Samples/s
const int32_t STEP = 25;          // alle 25 neuen Samples (= 1 s) neu berechnen
const uint32_t FINGER_THRESHOLD = 50000;

uint32_t irBuffer[BUFFER_LEN];
uint32_t redBuffer[BUFFER_LEN];

int32_t spo2;
int8_t validSPO2;
int32_t heartRate;
int8_t validHeartRate;

void readSample(int32_t i) {
  while (!particleSensor.available()) particleSensor.check();
  redBuffer[i] = particleSensor.getRed();
  irBuffer[i] = particleSensor.getIR();
  particleSensor.nextSample();
}

void setup() {
  Serial.begin(9600);
  Wire.begin(21, 22);  // SDA = D21, SCL = D22

  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 not found. Verkabelung pruefen!");
    while (1) delay(100);
  }

  byte ledBrightness = 60;  // 0 = aus bis 255 = 50 mA
  byte sampleAverage = 4;   // 1, 2, 4, 8, 16, 32
  byte ledMode = 2;         // 2 = Rot + IR
  int sampleRate = 100;     // 100 / 4 (Mittelung) = 25 Samples/s
  int pulseWidth = 411;     // 69, 118, 215, 411
  int adcRange = 4096;      // 2048, 4096, 8192, 16384
  particleSensor.setup(ledBrightness, sampleAverage, ledMode, sampleRate, pulseWidth, adcRange);

  Serial.println("MAX30102 bereit. Finger ruhig auf den Sensor legen.");

  // Puffer einmal komplett füllen (ca. 4 Sekunden)
  for (int32_t i = 0; i < BUFFER_LEN; i++) readSample(i);
}

void loop() {
  // Älteste 25 Samples verwerfen, Rest nach vorne schieben
  for (int32_t i = STEP; i < BUFFER_LEN; i++) {
    redBuffer[i - STEP] = redBuffer[i];
    irBuffer[i - STEP] = irBuffer[i];
  }
  // 25 neue Samples einlesen (ca. 1 Sekunde)
  for (int32_t i = BUFFER_LEN - STEP; i < BUFFER_LEN; i++) readSample(i);

  // Finger erkannt?
  uint64_t irSum = 0;
  for (int32_t i = 0; i < BUFFER_LEN; i++) irSum += irBuffer[i];
  uint32_t irAvg = irSum / BUFFER_LEN;

  if (irAvg < FINGER_THRESHOLD) {
    Serial.print("IR=");
    Serial.print(irAvg);
    Serial.println("  Kein Finger erkannt");
    return;
  }

  maxim_heart_rate_and_oxygen_saturation(irBuffer, BUFFER_LEN, redBuffer,
                                         &spo2, &validSPO2, &heartRate, &validHeartRate);

  Serial.print("IR=");
  Serial.print(irAvg);

  Serial.print("  Puls: ");
  if (validHeartRate && heartRate > 20 && heartRate < 250) {
    Serial.print(heartRate);
    Serial.print(" BPM");
  } else {
    Serial.print("-- BPM");
  }

  Serial.print("  SpO2: ");
  if (validSPO2 && spo2 > 0) {
    Serial.print(spo2);
    Serial.println(" %");
  } else {
    Serial.println("-- %");
  }
}
