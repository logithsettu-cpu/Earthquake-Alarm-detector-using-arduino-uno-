// Earthquake Alarm Detector using Arduino Uno + ADXL335 (A0, A1, A2)

const int PIN_X = A0;
const int PIN_Y = A1;
const int PIN_Z = A2;
const int PIN_LED = 8;
const int PIN_BUZZER = 9;

// Calibration & detection parameters (tune for your table/mount)
const int CALIBRATION_SAMPLES = 200;
const float DELTA_THRESHOLD = 45.0;        // Sudden acceleration delta (ADC units)
const int CONSECUTIVE_HITS_REQUIRED = 3;   // Filters single-sample electrical spikes
const unsigned long ALARM_DURATION_MS = 8000;
const unsigned long SAMPLE_INTERVAL_MS = 20;

float baseX = 0.0;
float baseY = 0.0;
float baseZ = 0.0;
float prevMag = 0.0;

int hitCount = 0;
bool alarmActive = false;
unsigned long alarmEndTime = 0;
unsigned long lastSampleTime = 0;
unsigned long lastBeepTime = 0;
bool buzzerState = false;

float readMagnitude(int xRaw, int yRaw, int zRaw) {
  float dx = xRaw - baseX;
  float dy = yRaw - baseY;
  float dz = zRaw - baseZ;
  return sqrt(dx * dx + dy * dy + dz * dz);
}

void calibrateSensor() {
  long sumX = 0, sumY = 0, sumZ = 0;

  digitalWrite(PIN_LED, HIGH);
  Serial.println("Calibrating... keep sensor still.");

  for (int i = 0; i < CALIBRATION_SAMPLES; i++) {
    sumX += analogRead(PIN_X);
    sumY += analogRead(PIN_Y);
    sumZ += analogRead(PIN_Z);
    delay(10);
  }

  baseX = sumX / (float)CALIBRATION_SAMPLES;
  baseY = sumY / (float)CALIBRATION_SAMPLES;
  baseZ = sumZ / (float)CALIBRATION_SAMPLES;
  prevMag = 0.0;

  digitalWrite(PIN_LED, LOW);
  Serial.print("Baseline X/Y/Z: ");
  Serial.print(baseX, 1); Serial.print(", ");
  Serial.print(baseY, 1); Serial.print(", ");
  Serial.println(baseZ, 1);
}

void setup() {
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  // EXTERNAL requires a suitable reference voltage connected to AREF.
  // If you are not connecting a reference to AREF, comment out this line.
  analogReference(EXTERNAL);

  Serial.begin(9600);
  delay(1000);
  calibrateSensor();
}

void loop() {
  unsigned long now = millis();

  if (now - lastSampleTime >= SAMPLE_INTERVAL_MS) {
    lastSampleTime = now;

    int xRaw = analogRead(PIN_X);
    int yRaw = analogRead(PIN_Y);
    int zRaw = analogRead(PIN_Z);

    float mag = readMagnitude(xRaw, yRaw, zRaw);
    float delta = fabs(mag - prevMag);
    prevMag = mag;

    // Print delta to Serial Monitor / Serial Plotter for threshold tuning
    Serial.println(delta);

    if (delta >= DELTA_THRESHOLD) {
      hitCount++;
    } else if (hitCount > 0) {
      hitCount--;
    }

    if (hitCount >= CONSECUTIVE_HITS_REQUIRED) {
      alarmActive = true;
      alarmEndTime = now + ALARM_DURATION_MS;
      hitCount = 0;
      Serial.println("ALERT: Seismic vibration detected!");
    }
  }

  if (alarmActive) {
    if (now < alarmEndTime) {
      if (now - lastBeepTime >= 250) {
        lastBeepTime = now;
        buzzerState = !buzzerState;
        digitalWrite(PIN_LED, buzzerState ? HIGH : LOW);
        if (buzzerState) {
          tone(PIN_BUZZER, 2400);
        } else {
          noTone(PIN_BUZZER);
        }
      }
    } else {
      alarmActive = false;
      buzzerState = false;
      digitalWrite(PIN_LED, LOW);
      noTone(PIN_BUZZER);
    }
  }
}
