#include "sensorinterface.h"

#include <arduino.h>
#include "data.h"


void readSensor() {
  // Implement sensor reading logic here
  // Update the global 'data' structure with the latest sensor values
  data.ax = data.ax + 0.1;
  data.ay = data.ay + 0.1;
  data.az = data.az + 0.1;
  data.gx = data.gx + 0.1;
  data.gy = data.gy + 0.1;
  data.gz = data.gz + 0.1;
};

void calibrateSensor() {
    // Implement calibration logic here
};

void measureSensor() {
    // Implement measurement logic here
};

void resetSensor() {
    // Implement reset logic here
};

void updateLEDState() {
  uC.ledState = !uC.ledState;          // flip first...
  digitalWrite(LED_PIN, uC.ledState);  // ...then write the NEW state
};