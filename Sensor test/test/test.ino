#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

uint16_t BNO055_SAMPLERATE_DELAY_MS = 100;

// ✅ Adresse corrigée → 0x29
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x29, &Wire);

void setup(void)
{
  Serial.begin(9600);
  Wire.begin();  // ✅ Important pour Arduino Uno (A4/A5)

  Serial.println("Orientation Sensor Test");
  Serial.println("");

  if (!bno.begin())
  {
    Serial.println("Erreur : BNO055 non detecte !");
    while (1);
  }

  delay(1000);
  Serial.println("Capteur OK !");
}

void loop(void)
{
  sensors_event_t orientationData;

  // ✅ Lire uniquement l’orientation (plus simple)
  bno.getEvent(&orientationData, Adafruit_BNO055::VECTOR_EULER);

  Serial.print("X (Yaw): ");
  Serial.print(orientationData.orientation.x);
  Serial.print("  Y (Pitch): ");
  Serial.print(orientationData.orientation.y);
  Serial.print("  Z (Roll): ");
  Serial.println(orientationData.orientation.z);

  delay(200);
}