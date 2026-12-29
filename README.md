# Earthquake Alarm Detector Using Arduino UNO

An Arduino UNO-based earthquake vibration detection and alert prototype using an ADXL335 accelerometer. The system reads acceleration signals along the X, Y, and Z axes and activates an LED and buzzer when sudden vibration readings cross a configured threshold.

## Components
- Arduino UNO
- ADXL335 three-axis accelerometer
- LED
- Buzzer
- Jumper wires and breadboard

## Source code
Upload `Earthquake_Alarm_Detector.ino` to the Arduino UNO using the Arduino IDE.

## Important setup note
The sketch uses `analogReference(EXTERNAL)`. This requires a suitable reference voltage connected to the Arduino AREF pin. If you are not using an external analog reference, comment out `analogReference(EXTERNAL);` so the board uses its default reference.

## How it works
1. The Arduino samples the ADXL335 X, Y, and Z analog outputs.
2. It calibrates a baseline while the sensor is kept still.
3. It monitors changes in the readings.
4. If the configured vibration threshold is reached repeatedly, the LED and buzzer alert is activated.

## Note
This is an educational prototype for detecting vibration. It is not a certified earthquake detection or public warning device.
