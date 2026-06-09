#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>

// ===== OBJECT =====
extern Adafruit_BNO055 bno;

// ===== DATA =====
extern float data[3][3];
extern float timerDelay;
extern float alpha;
extern float RPY[3];

extern volatile bool flag;

// ===== FONCTIONS =====
void initSensor();
void setupTimer();

// lecture capteur
void readRawData();

// calcul angles
float calcRoll();
float calcPitch();
float calcYaw();
void calcRPY();
void calibration();

// extraction
void extractRPY(int *roll, int *pitch, int *yaw);

#endif