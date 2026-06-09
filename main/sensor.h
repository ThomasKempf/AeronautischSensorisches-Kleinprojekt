#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>

extern volatile bool flag;
// ===== FONCTIONS =====
void initSensor();
void setupTimer();
void readRawData();

// calcul angles
void calcRPY(float offset[]);
void nextStepCalibration(float max[],float min[],float oldValue[],uint8_t calibStep[],uint8_t tendance[]);

// extraction
void extractRPY(int *roll, int *pitch, int *yaw);

#endif