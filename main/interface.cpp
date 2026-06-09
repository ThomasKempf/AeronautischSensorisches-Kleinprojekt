#include "interface.h"

// ===== PINS =====
#define OLED_CS    10
#define OLED_DC    9
#define OLED_RESET 8

// ===== DISPLAY =====
Adafruit_SSD1306 display(128, 64, &SPI, OLED_DC, OLED_RESET, OLED_CS);

// ===== DATA =====
uint8_t center[2] = {64, 32};
uint8_t intRadius = 15;
uint8_t extRadius = 31;


void makeStaticTextZone(uint8_t x, uint8_t y,String text)
{
  display.setCursor(x, y);
  display.print(text);
}

void drawCompassLetters(float yaw)
{
  int r = intRadius + 8; // légèrement à l'extérieur
  // angles des directions (en degrés)
  const int angles[4] = {0, 90, 180, 270};
  const char* labels[4] = {"N", "E", "S", "W"};
  for (int i = 0; i < 4; i++)
  {
    // correction avec yaw
    float angle = (angles[i] - yaw) * PI / 180.0;
    int x = center[0] + r * sin(angle);
    int y = center[1] - r * cos(angle);
    display.setCursor(x - 3, y - 3); // centrer un peu le texte
    display.print(labels[i]);
  }
}

void drawStaticRepresentation()
{
  display.drawCircle(center[0], center[1], intRadius, SSD1306_WHITE);
  display.drawCircle(center[0], center[1], extRadius, SSD1306_WHITE);
  // pointeur fixe (vers le haut = nord écran)
  display.drawLine(center[0], center[1], center[0], center[1] - intRadius, SSD1306_WHITE);
  // centre
  display.fillCircle(center[0], center[1], 2, SSD1306_WHITE);
}


// ===== UI =====
void refrechPos(int yaw)
{
  display.clearDisplay();
  drawStaticRepresentation();
  makeStaticTextZone(0, 0, String(yaw));
  drawCompassLetters(yaw);
  display.display();
}


void calibrationInstruction(uint8_t calibStep[])
{
  display.clearDisplay();
  makeStaticTextZone(0, 0,"Place it horizontally");
  makeStaticTextZone(0, 10,"and rotate it at a");
  makeStaticTextZone(0, 20,"constant speed, alway");
  makeStaticTextZone(0, 30,"in the same direction");
  makeStaticTextZone(0, 50,"Calibration: ");
  makeStaticTextZone(80, 50,String(calibStep[0]+calibStep[1]));
  makeStaticTextZone(90, 50,"/ 6");
  display.display();
}
// Place the sensor horizontally and rotate it at a constant speed, always in the same direction, to calibrate it.
// ===== INIT =====
void initDisplay()
{
  if (!display.begin(SSD1306_SWITCHCAPVCC))
  {
    while (1);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.display();
}
