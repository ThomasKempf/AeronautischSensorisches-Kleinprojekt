#ifndef INTERFACE_H
#define INTERFACE_H

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ===== FONCTIONS =====
void refrechPos(int yaw);

// init
void initDisplay();
void calibrationInstruction(uint8_t calibStep[]);
bool OrientationAlarm(int r,int p);

#endif