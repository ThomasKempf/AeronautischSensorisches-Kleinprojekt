#include "interface.h"

// ===== PINS =====
#define OLED_CS    10
#define OLED_DC    9
#define OLED_RESET 8

// ===== DISPLAY =====
Adafruit_SSD1306 display(128, 64, &SPI, OLED_DC, OLED_RESET, OLED_CS);

TextZone yawText(0, 55, 30, 10);

// ===== DATA =====
uint8_t center[2] = {64, 32};
uint8_t extRadius = 20;

// ===== CLASS =====
TextZone::TextZone(uint8_t _x, uint8_t _y, uint8_t _w, uint8_t _h)
{
  x = _x;
  y = _y;
  width = _w;
  height = _h;
}


void TextZone::draw(const int &text)
{
  display.fillRect(x, y, width, height, SSD1306_BLACK);
  display.setCursor(x, y);
  display.print(text);
}


void makeStaticTextZone(uint8_t x, uint8_t y, const String &text)
{
  display.setCursor(x, y);
  display.print(text);
}
// ===== CORE RENDER =====

void drawPlane(uint8_t diameter, uint8_t wingspan, float yaw)
{
  uint8_t radius = diameter / 2;
  // Centre
  int cx = center[0];
  int cy = center[1];
  display.fillCircle(cx, cy, (wingspan/2)+2,  SSD1306_BLACK);
  // Angle en radians
  float angle = yaw * PI / 180.0;
  // Direction principale (avant de l'avion)
  float dx = sin(angle);
  float dy = -cos(angle);
  // Direction perpendiculaire (ailes)
  float px = cos(angle);
  float py = sin(angle);
  // ===== Corps (cercle centre) =====
  display.fillCircle(cx, cy, radius, SSD1306_WHITE);
  // ===== Ailes (ligne perpendiculaire) =====
  int halfWings = wingspan / 2;
  int x1 = cx + px * halfWings;
  int y1 = cy + py * halfWings;
  display.drawLine(cx, cy, x1, y1, SSD1306_WHITE);
}


// ===== UI =====
void refrechPos(int roll, int pitch, int yaw)
{
  display.fillRect(105, 45, 30, 10, SSD1306_BLACK);
  display.setCursor(105, 45);
  drawPlane(10, 32,yaw);
  display.display();
}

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
  display.drawCircle(center[0], center[1], extRadius, SSD1306_WHITE);
  makeStaticTextZone(0, 0, "Roll");
  makeStaticTextZone(98, 0, "Pitch");
  makeStaticTextZone(0, 45, "Yaw");
  display.display();
}
