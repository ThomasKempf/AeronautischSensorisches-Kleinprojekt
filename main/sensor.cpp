#include "sensor.h"
#include <utility/imumaths.h>
#include <avr/interrupt.h>

// ===== OBJECT =====
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x29, &Wire);

// ===== DATA =====
float data[3][3]; // accel / giro / magnetic
float timerDelay = 0.1; // s
float alpha = 0.98;
float RPY[3] = {0.0, 0.0, 0.0};
float offset[2];

volatile bool flag = false;

// ===== TIMER =====
void setupTimer()
{
  cli();
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;

  OCR1A = 1562; // 100ms

  TCCR1B |= (1 << WGM12);
  TCCR1B |= (1 << CS12) | (1 << CS10);

  TIMSK1 |= (1 << OCIE1A);
  sei();
}

// ===== INTERRUPT =====
ISR(TIMER1_COMPA_vect)
{
  flag = true;
}

// ===== INIT =====
void initSensor()
{
  Wire.begin();

  if (!bno.begin())
  {
    while (1);
  }

  delay(1000);

  bno.setMode(OPERATION_MODE_CONFIG);
  delay(50);
  bno.setMode(OPERATION_MODE_AMG);
  delay(50);

  setupTimer();
}




// ===== READ =====
void readRawData()
{
  sensors_event_t sensorValue[3];

  bno.getEvent(&sensorValue[0], Adafruit_BNO055::VECTOR_ACCELEROMETER); // m/s
  bno.getEvent(&sensorValue[1], Adafruit_BNO055::VECTOR_GYROSCOPE); // rad/s
  bno.getEvent(&sensorValue[2], Adafruit_BNO055::VECTOR_MAGNETOMETER); // µT
  // accéléromètre pour les positions stable, ce base sur la gravité pour connaitre l'orientation
  data[0][0] = sensorValue[0].acceleration.x;
  data[0][1] = sensorValue[0].acceleration.y;
  data[0][2] = sensorValue[0].acceleration.z;

  data[1][0] = sensorValue[1].gyro.x;
  data[1][1] = sensorValue[1].gyro.y;
  data[1][2] = sensorValue[1].gyro.z;

  data[2][0] = sensorValue[2].magnetic.x;
  data[2][1] = sensorValue[2].magnetic.y;
  data[2][2] = sensorValue[2].magnetic.z;
}

void updateMinMax(float min[], float max[],uint8_t i)
{
    if(data[2][i] > max[i])
    {
      max[i] = data[2][i];
    }
    else if(data[2][i] < min[i])
    {
      min[i] = data[2][i];
    }
}


void controlTendance(uint8_t i, uint8_t tendance[], uint8_t calibStep[],float oldValue[])
{
  uint8_t newTendance = 2; // 0 negatif, 1 positif, 2 undef
  uint8_t step = 10;
  // check new tendance
  if (oldValue[i] > (data[2][i]+step)) // tendance positif 1
  {
    newTendance = 1;
    oldValue[i] = data[2][i];
  }
  else if (oldValue[i] < (data[2][i]-step)) // tendance negatif 0
  {
    newTendance = 0;
    oldValue[i] = data[2][i];
  }
  // refrech calibStep
  // Serial.print("i ");
  // Serial.print(i);
  // Serial.print(" / oldValue ");
  // Serial.print(oldValue[i]);
  // Serial.print(" / dta ");
  // Serial.print(data[2][i]);
  // Serial.print(" / newTandance ");
  // Serial.print(newTendance);
  // Serial.print("/ tendance ");
  // Serial.print(tendance[i]);
  // Serial.print(" / calibStep ");
  // Serial.print(calibStep[0]);
  // Serial.print(" ");
  // Serial.println(calibStep[1]);
  if ((newTendance != 2) && (newTendance != tendance[i]))
  {
    calibStep[i] = calibStep[i] + 1;
    tendance[i] = newTendance;
  }
}


void calibration()
{
  Serial.begin(115200);
  float max[2],min[2],oldValue[2] = {10000};
  uint8_t calibStep[2] = {0, 0}; // 1 repere tendance - 2 repere inverse tendance - 3 calib OK 
  uint8_t tendance[2] = {2, 2}; // 0 negatif, 1 positif, 2 undef
  do 
  {
    if (flag)
    {
      flag = false;
      readRawData();
      for (uint8_t i = 0; i < 2; i++)
      {
        if (oldValue[i] == 10000)
        {
          oldValue[i] = data[2][i];
        }
        else
        {
          updateMinMax(max,min,i);
          controlTendance(i, tendance, calibStep, oldValue);
        }
      }
    }
    Serial.print("calibStep ");
    Serial.print(calibStep[0]);
    Serial.print(" ");
    Serial.println(calibStep[1]);
  } 
  while ((calibStep[0] < 3) || (calibStep[1] < 3));
  for (uint8_t i = 0; i < 2; i++)
  {
    offset[i] = min[i] + ((max[i]-min[i])/2);
  }
}


// ===== CALCUL =====
float calcRoll()
{
  float rollA = atan2(data[0][1], data[0][2]);
  float accel = data[1][0] * timerDelay;
  float roll = rollA + accel;
  return roll;
}

float calcPitch()
{
  float pitchA = atan2(-data[0][0],
                         sqrt(data[0][1] * data[0][1] +
                              data[0][2] * data[0][2]));
  float accel = data[1][1] * timerDelay;
  float pitch = pitchA + accel;
  return pitch;
}

float calcYaw()
{
  float yaw = atan2(data[2][1], data[2][0]);
  return yaw;
}

void calcRPY()
{
  RPY[0] = calcRoll();
  RPY[1] = calcPitch();
  RPY[2] = calcYaw();
}

// ===== OUTPUT =====
void extractRPY(int *roll, int *pitch, int *yaw)
{
  *roll = RPY[0]*180/PI;
  *pitch = RPY[1]*180/PI;
  *yaw = RPY[2]*180/PI;
}
