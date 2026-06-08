#include "sensor.h"
#include "interface.h"

void setup()
{
  initSensor();
  initDisplay();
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
    refrechPos(r, p, y);
    //refreshCompass(y);
  }
}