#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x29, &Wire);
float data[3][3], oldData[3][3]; // accel gyro mag (xyz)

void setup(void)
{
  // begin communication
  Serial.begin(250000);
  Wire.begin();
  if (!bno.begin())
  {
    Serial.println("Erreur : BNO055 not detect !");
  }
  delay(1000);
  // config row data mode
  bno.setMode(OPERATION_MODE_CONFIG);
  delay(50);
  bno.setMode(OPERATION_MODE_AMG);
  delay(50);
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


void printToPython()
{
  //Format CSV simple : accel, gyro, mag
  for (int i = 0; i < 3; i++) 
  {
    for (int j = 0; j < 3; j++) 
     {
      Serial.print(data[i][j]); Serial.print(",");
     }
  }
  Serial.println();
}



void loop(void)
{
  readRowData();
  printToPython();
  delay(100);
}
