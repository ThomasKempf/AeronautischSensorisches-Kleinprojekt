#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x29, &Wire);
sensors_event_t accel, gyro, mag;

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
  bno.getEvent(&accel, Adafruit_BNO055::VECTOR_ACCELEROMETER);
  bno.getEvent(&gyro, Adafruit_BNO055::VECTOR_GYROSCOPE);
  bno.getEvent(&mag, Adafruit_BNO055::VECTOR_MAGNETOMETER);
}


void printRowData()
{
  Serial.println("------");
  // ✅ Accéléromètre
  Serial.print("Accel (m/s²): ");
  Serial.print(accel.acceleration.x);
  Serial.print(" ");
  Serial.print(accel.acceleration.y);
  Serial.print(" ");
  Serial.println(accel.acceleration.z);
  // ✅ Gyroscope
  Serial.print("Gyro (rad/s): ");
  Serial.print(gyro.gyro.x);
  Serial.print(" ");
  Serial.print(gyro.gyro.y);
  Serial.print(" ");
  Serial.println(gyro.gyro.z);
  // ✅ Magnétomètre
  Serial.print("Mag (uT): ");
  Serial.print(mag.magnetic.x);
  Serial.print(" ");
  Serial.print(mag.magnetic.y);
  Serial.print(" ");
  Serial.println(mag.magnetic.z);
}


void loop(void)
{
  readRowData();
  printRowData();
  delay(200);
}
