#pragma once

void readSensor(); // Function to read sensor data and update the global 'data' structure
void computeMagnitude(); // Function to compute the magnitude of acceleration and gyroscope data
void calibrateSensor();
void measureSensor();
void resetSensor();
void updateLEDState();