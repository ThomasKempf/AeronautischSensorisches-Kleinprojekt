#include "sensor.h"
#include <utility/imumaths.h>
#include <avr/interrupt.h>

// ===== OBJECT =====
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x29, &Wire);

// ===== DATA =====
float data[3][3]; // accel / giro / magnetic
float timerDelay = 0.1; // s
float RPY[3] = {0.0, 0.0, 0.0};

volatile bool flag = false;

struct OneEuroFilter {
  float prev;
  float prev_d;
};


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
  if ((newTendance != 2) && (newTendance != tendance[i]))
  {
    if(calibStep[i] < 3)
    {
      calibStep[i] = calibStep[i] + 1;
    }
    tendance[i] = newTendance;
  }
}


void nextStepCalibration(float max[],float min[],float oldValue[],uint8_t calibStep[],uint8_t tendance[])
{
  for (uint8_t i = 0; i < 2; i++)
  {
    if (oldValue[i] == 10000)
    {
      oldValue[i] = data[2][i];
      for (uint8_t j = 0; j < 2; j++)
      {
        min[i] = data[2][i];
        max[i] = data[2][i];
      }
    }
    else
    {
      updateMinMax(max,min,i);
      controlTendance(i, tendance, calibStep, oldValue);
    }
  }
}


float oneEuroFilter(float x, OneEuroFilter* f, float dt)
{
  float minCutoff = 0.01;  // fréquence de base
  float beta = 0.02;       // réactivité (IMPORTANT)
  float dCutoff = 10;    // filtre dérivée
  // dérivée
  float dx = (x - f->prev) / dt; // différence entre nouvelle et encienne mesure, divisé par le temps, une sorte de vitesse
  float lowPassFilter_d = 1.0 / (2 * PI * dCutoff * dt);
  float alpha_d = 1.0 / (1.0 + lowPassFilter_d);
  f->prev_d = alpha_d * dx + (1 - alpha_d) * f->prev_d; // filtre la différence 
  // cutoff adaptatif
  float cutoff = minCutoff + beta * abs(f->prev_d); // 
  float lowPassFilter = 1.0 / (2 * PI * cutoff * dt);
  float alpha = 1.0 / (1.0 + lowPassFilter);
  // filtre principal
  float result = alpha * x + (1 - alpha) * f->prev;
  f->prev = result;
  return result;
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


OneEuroFilter xFilter = {0, 0};
OneEuroFilter yFilter = {0, 0};

float calcYaw(float offset[])
{
  float xF = oneEuroFilter((data[2][0] - offset[0]) * (-1), &xFilter, timerDelay);
  float yF = oneEuroFilter((data[2][1] - offset[1]) * (-1), &yFilter, timerDelay);
  float yaw = atan2(yF,xF);
  yaw = yaw + PI;
  return yaw;
}


void calcRPY(float offset[])
{
  RPY[0] = calcRoll();
  RPY[1] = calcPitch();
  RPY[2] = calcYaw(offset);
}

// ===== OUTPUT =====
void extractRPY(int *roll, int *pitch, int *yaw)
{
  *roll = RPY[0]*180/PI;
  *pitch = RPY[1]*180/PI;
  *yaw = RPY[2]*180/PI;
}
