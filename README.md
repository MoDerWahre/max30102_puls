# MAX30102-Puls- und SpO2-Messung mit dem ESP32

Misst Puls und Sauerstoffsättigung (SpO2) mit einem MAX30102-Sensor und gibt sie einmal pro Sekunde über die serielle Schnittstelle aus.
Basiert auf der SunFounder-Lektion 14 (MAX30102) und dem SpO2-Beispiel (Example8_SPO2, Maxim-Algorithmus) der SparkFun-Bibliothek.

## Hardware

- ESP32-Board (ESP32-D0WD-V3, CP2102, Board-Typ in Arduino: „ESP32 Dev Module“)
- MAX30102-Modul

## Verkabelung

| MAX30102 | ESP32 |
|----------|-------|
| VIN      | 3V3   |
| GND      | GND   |
| SDA      | D21   |
| SCL      | D22   |

## Bibliothek

SparkFun MAX3010x Pulse and Proximity Sensor Library (getestet mit 1.1.2)

## Kompilieren und Hochladen

```
arduino-cli compile --fqbn esp32:esp32:esp32 .
arduino-cli upload --fqbn esp32:esp32:esp32 -p COM5 .
```

Serieller Monitor: 9600 Baud.

## Ausgabe

```
IR=<Wert>  Puls: <Wert> BPM  SpO2: <Wert> %
```

- Nach dem Start dauert es ca. 4 Sekunden bis zur ersten Ausgabe.
- Ist der IR-Wert kleiner als 50000, erscheint „Kein Finger erkannt“.
- „--“ bedeutet, dass der Algorithmus keinen gültigen Wert berechnen konnte (z. B. weil sich der Finger bewegt hat).
- Am genauesten wird es, wenn der Finger ruhig und mit gleichmäßigem Druck aufliegt (z. B. mit einem Gummiband fixiert).

Hinweis: Das ist kein Medizingerät. Die Werte sind nur Richtwerte.
