#include "sensor.h"
#include "interface.h"

float offset[2];
int r, p, y;

void calibration()
{
  float max[2],min[2],oldValue[2] = {10000, 10000};
  uint8_t calibStep[2] = {0, 0}; // 1 repere tendance - 2 repere inverse tendance - 3 calib OK 
  uint8_t tendance[2] = {2, 2}; // 0 negatif, 1 positif, 2 undef
  calibrationInstruction(calibStep);
  do 
  {
    if (flag)
    {
      flag = false;
      readRawData();
      calcRPY(offset);
      extractRPY(&r, &p, &y);
      bool OrientationOk = OrientationAlarm(r,p);
      if (OrientationOk)
      {
      nextStepCalibration(max ,min ,oldValue ,calibStep ,tendance);
      calibrationInstruction(calibStep);
      }
    }
  } 
  while ((calibStep[0] < 3) || (calibStep[1] < 3));
  for (uint8_t i = 0; i < 2; i++)
  {
    offset[i] = min[i] + ((max[i]-min[i])/2);
  }
}

void setup()
{
  Serial.begin(115200);
  initSensor();
  initDisplay();
  calibration();
}

void loop()
{
  if (flag)
  {
    flag = false;
    readRawData();
    calcRPY(offset);
    extractRPY(&r, &p, &y);
    OrientationAlarm(r,p);
    bool OrientationOk = OrientationAlarm(r,p);
    if (OrientationOk)
    {
      refrechPos(y);
    }
  }
}