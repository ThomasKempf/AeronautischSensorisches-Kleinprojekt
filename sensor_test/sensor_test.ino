#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <avr/interrupt.h>

// ===== BNO055 =====
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x29, &Wire);

// ===== DATA =====
float data[3][3];
float timerDelay = 0.1, alpha = 0.98; //s
float RPY[3];
// ===== TIMER FLAG =====
volatile bool flag = false;


// ===== TIMER SETUP (100 ms) =====
void setupTimer()
{
  cli(); // disable interrupts
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;
  // Arduino 16 MHz
  // prescaler 1024 → 15625 Hz
  // 100 ms → 1562 ticks
  OCR1A = 1562;
  TCCR1B |= (1 << WGM12); // CTC mode
  TCCR1B |= (1 << CS12) | (1 << CS10); // prescaler 1024
  TIMSK1 |= (1 << OCIE1A); // enable compare interrupt
  sei(); // enable interrupts
}
// ===== INTERRUPT =====
ISR(TIMER1_COMPA_vect)
{
  flag = true; // signal au loop
}


// ===== SETUP =====
void setup(void)
{
  Serial.begin(250000);
  Wire.begin();
  if (!bno.begin())
  {
    Serial.println("Erreur : BNO055 non detecte !");
    while (1);
  }
  delay(1000);
  bno.setMode(OPERATION_MODE_CONFIG);
  delay(50);
  bno.setMode(OPERATION_MODE_AMG);
  delay(50);
  setupTimer();
}


void readRowData()
{
  sensors_event_t sensorValue[3];
  bno.getEvent(&sensorValue[0], Adafruit_BNO055::VECTOR_ACCELEROMETER);
  bno.getEvent(&sensorValue[1], Adafruit_BNO055::VECTOR_GYROSCOPE);
  bno.getEvent(&sensorValue[2], Adafruit_BNO055::VECTOR_MAGNETOMETER);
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


float calcRoll()
{
  float rollAcc = atan2(data[0][1], data[0][2]);
  float roll = RPY[0] + data[1][0]*timerDelay;
  roll = alpha * roll + (1 - alpha) * rollAcc;
  return roll;
}


float calcPitch()
{
  float pitchAcc = atan2(-data[0][0], sqrt(data[0][1]*data[0][1] + data[0][2]*data[0][2]));
  float pitch = RPY[1] + data[1][1]*timerDelay;
  pitch = alpha * pitch + (1 - alpha) * pitchAcc;
  return pitch;
}



float calcYaw()
{
  float magX_comp = data[2][0] * cos(RPY[1]) + data[2][2] * sin(RPY[1]);
  float magY_comp = data[2][0] * sin(RPY[0])*sin(RPY[1]) + data[2][1] * cos(RPY[0]) - data[2][2] * sin(RPY[0])*cos(RPY[1]);
  float yawMag = atan2(-magY_comp, magX_comp);
  float yaw = RPY[2] + data[1][2]*timerDelay;
  yaw = alpha * yaw + (1 - alpha) * yawMag;
  return yaw;
}


void calcRPY()
{
  RPY[0] = calcRoll();
  RPY[1] = calcPitch();
  RPY[2] = calcYaw();
}


void printRowData()
{
  const char* sensorNames[3] = {
    "Accel (m/s²): ",
    "Gyro (rad/s): ",
    "Mag (uT): "
  };
  Serial.println("------");
  for (int i = 0; i < 3; i++) 
  {
    Serial.print(sensorNames[i]);
    for (int j = 0; j < 3; j++) 
     {
      Serial.print(data[i][j]);
      Serial.print(" ");
     }
    Serial.println(" ");
  }
}


void printRPY()
{
  Serial.print("Roll (°): ");
  Serial.print(RPY[0]* 180 / PI);
  Serial.print("  Pitch (°): ");
  Serial.print(RPY[1]* 180 / PI);
  Serial.print("  Yaw (°): ");
  Serial.println(RPY[2]* 180 / PI);
}


void printToPython()
{
  for (int i = 0; i < 3; i++) 
  {
    for (int j = 0; j < 3; j++) 
    {
      Serial.print(data[i][j]);

      // ajouter une virgule sauf dernier élément
      if (!(i == 2 && j == 2)) 
      {
        Serial.print(",");
      }
    }
  }

  Serial.println();
}


// ===== LOOP =====
void loop(void)
{
  if (flag)
  {
    flag = false;
    readRowData();
    calcRPY();
    printToPython();
  }
}