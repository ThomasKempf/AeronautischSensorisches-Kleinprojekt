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


void makeStaticTextChar(uint8_t x, uint8_t y,const char* text)
{
  display.setCursor(x, y);
  display.print(text);
}

void makeStaticTextInt(uint8_t x, uint8_t y,int text)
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
  makeStaticTextInt(0, 0, yaw);
  drawCompassLetters(yaw);
  display.display();
}


void calibrationInstruction(uint8_t calibStep[])
{
  display.clearDisplay();
  makeStaticTextChar(0, 0,"Place it horizontally");
  makeStaticTextChar(0, 10,"and rotate it at a");
  makeStaticTextChar(0, 20,"constant speed, alway");
  makeStaticTextChar(0, 30,"in the same direction");
  makeStaticTextChar(0, 50,"Calibration: ");
  makeStaticTextInt(80, 50,(calibStep[0]+calibStep[1]));
  makeStaticTextChar(90, 50,"/ 6");
  display.display();
}
// Place the sensor horizontally and rotate it at a constant speed, always in the same direction, to calibrate it.
// ===== INIT =====

bool OrientationAlarm(int r,int p)
{
  int limit = 10;
  if (((r > limit) || (r < (limit*(-1)))) || ((p > limit) || (p < (limit*(-1)))))
  {
    display.clearDisplay();
    makeStaticTextChar(10, 10,"Horizontal limit");
    makeStaticTextChar(10, 20,"overrun");
    makeStaticTextChar(10, 40,"ROLL");
    makeStaticTextInt(50, 40,r);
    makeStaticTextChar(10, 50,"PITCH");
    makeStaticTextInt(50, 50,p);
    display.display();
    return false;
  }
  return true;
}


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
