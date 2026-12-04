/*
  ZMPT101B Calibration Sketch - ESP32 version
  Matches the pin and ADC resolution used in esp32_appliance_monitor.ino

  WIRING:
    ZMPT101B VCC -> ESP32 3.3V
    ZMPT101B GND -> ESP32 GND
    ZMPT101B OUT -> ESP32 GPIO34

  HOW TO USE:
    1. Disconnect mains from the ZMPT101B primary side.
    2. Upload this sketch, open Serial Monitor at 115200 baud.
    3. Carefully reconnect mains to the ZMPT101B primary side.
    4. Watch "Raw RMS" printed once per second. Power down and adjust
       the onboard pot if it's pinned near 0 or near 2048 (clipping).
    5. With mains connected, measure the real mains voltage with a
       multimeter across the same live/neutral points.
    6. Compute: CALIBRATION_FACTOR = multimeter_voltage / Raw_RMS
    7. Copy that number into ZMPT_CALIBRATION_FACTOR in
       esp32_appliance_monitor.ino

  SAFETY: Never touch the module or mains wiring while powered.
*/

const int SENSOR_PIN = 34;
const int SAMPLES = 600;
const int ADC_MIDPOINT = 2048;   // 12-bit ADC midpoint (0-4095)

// CALIBRATION_FACTOR = multimeter_voltage / 435.5
float CALIBRATION_FACTOR = 0.5525;

void setup() {
  Serial.begin(115200);
  delay(500);
  analogReadResolution(12);
  Serial.println();
  Serial.println("ZMPT101B Calibration - ESP32");
  Serial.println("Adjust the pot first, then compute CALIBRATION_FACTOR once stable.");
}

float readRawRMS() {
  double sumSquares = 0;
  for (int i = 0; i < SAMPLES; i++) {
    int raw = analogRead(SENSOR_PIN);
    int centered = raw - ADC_MIDPOINT;
    sumSquares += (double)centered * centered;
    delayMicroseconds(150);
  }
  double meanSquare = sumSquares / SAMPLES;
  return sqrt(meanSquare);
}

void loop() {
  float rawRMS = readRawRMS();
  float calibratedVoltage = rawRMS * CALIBRATION_FACTOR;

  Serial.print("Raw RMS: ");
  Serial.print(rawRMS, 2);
  Serial.print("   |   Calibrated Voltage: ");
  Serial.print(calibratedVoltage, 1);
  Serial.println(" V");

  delay(1000);
}
