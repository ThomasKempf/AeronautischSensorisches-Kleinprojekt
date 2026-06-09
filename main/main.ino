#include "sensor.h"
#include "interface.h"

void setup()
{
  initSensor();
  initDisplay();
  calibrationInstruction();
  calibration();
}

void loop()
{
  if (flag)
  {
    flag = false;
    readRawData();
    calcRPY();
    int r, p, y;
    extractRPY(&r, &p, &y);
    refrechPos(y);
  }
}