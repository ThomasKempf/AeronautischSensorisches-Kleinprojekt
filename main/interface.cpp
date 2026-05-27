#include "interface.h"

// ===== PINS =====
#define OLED_CS    10
#define OLED_DC    9
#define OLED_RESET 8

// ===== DISPLAY =====
Adafruit_SSD1306 display(128, 64, &SPI, OLED_DC, OLED_RESET, OLED_CS);

// ===== TEXT ZONES =====
TextZone rollText(0, 12, 30, 10);
TextZone pitchText(98, 12, 30, 10);
TextZone yawText(0, 55, 30, 10);

// ===== DATA =====
uint8_t center[2] = {64, 32};
uint8_t extRadius = 30;
uint8_t intRadius = 20;

int8_t cxn = center[0] - extRadius;
int8_t cxp = center[0] + extRadius;
int8_t cyn = center[1] - extRadius;
int8_t cyp = center[1] + extRadius;

int32_t ext2 = (extRadius - 1) * (extRadius - 1);
int32_t int2 = (intRadius + 1) * (intRadius + 1);
int32_t intMini2 = (intRadius - 1) * (intRadius - 1);

float PI2 = (2 * PI);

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


// ===== DRAW =====
void drawHalfCircleHorizontal(uint8_t cx, uint8_t cy, uint8_t r)
{
  for (int y = -r; y <= 0; y++)
  {
    uint8_t xSpan = sqrt(r * r - y * y);
    display.drawFastHLine(cx - xSpan, cy + y, 2 * xSpan, SSD1306_WHITE);
  }
}

void creatCenterCercle()
{
  display.drawCircle(center[0], center[1], extRadius, SSD1306_WHITE);
  drawHalfCircleHorizontal(center[0], center[1], extRadius + 1);
  display.drawCircle(center[0], center[1], intRadius, SSD1306_INVERSE);
}

// ===== CORE RENDER =====
void refreshCercle(int roll, int pitch)
{
  float rx = cos(roll*PI/180);
  float ry = sin(roll*PI/180);

  // ✅ point pivot (pitch)
  float lengPitch = intRadius * sin(pitch*PI/180);
  int16_t centerPitchX = center[0] + lengPitch * ry;
  int16_t centerPitchY = center[1] + lengPitch * rx;
  int8_t dx = cxn - center[0];
  int16_t dx2 = dx * dx;

  for (uint8_t x = cxn; x <= cxp; x++)
  {
    int8_t dy = center[1] - cyn;
    int16_t dy2 = dy * dy;

    for (uint8_t y = cyn; y <= cyp; y++)
    {
      int16_t dist2 = dx2 + dy2;

      // ✅ intérieur (ligne déplacée)
      if (dist2 < intMini2)
      {
        int16_t dxp = x - centerPitchX;
        int16_t dyp = centerPitchY - y;

        float cross = dxp * ry - dyp * rx;

        if (cross >= 0)
          display.drawPixel(x, y, SSD1306_BLACK);
        else
          display.drawPixel(x, y, SSD1306_WHITE);
      }
      // ✅ couronne extérieure
      else if (dist2 >= int2 && dist2 <= ext2)
      {
        int16_t cross = dx * ry - dy * rx;

        if (cross >= 0)
          display.drawPixel(x, y, SSD1306_BLACK);
        else
          display.drawPixel(x, y, SSD1306_WHITE);
      }

      dy--;
      dy2 += -2 * (dy + 1) + 1;
    }

    dx++;
    dx2 += 2 * dx - 1;
  }
}


String getDirection(float yaw)
{
    if (yaw < 0) yaw += 360;

    if (yaw >= 337.5 || yaw < 22.5) return "N";
    else if (yaw < 67.5) return "NE";
    else if (yaw < 112.5) return "E";
    else if (yaw < 157.5) return "SE";
    else if (yaw < 202.5) return "S";
    else if (yaw < 247.5) return "SW";
    else if (yaw < 292.5) return "W";
    else return "NW";
}


void drawPlane(uint8_t diameter, uint8_t wingspan)
{
  uint8_t radius = diameter / 2;
  // Centre
  uint8_t cx = center[0];
  uint8_t cy = center[1];
  // ===== Corps (cercle plein) =====
  display.fillCircle(cx, cy, radius, SSD1306_INVERSE);
  // ===== Ailes =====
  uint8_t halfWings = wingspan / 2;
  for (uint8_t i = 0; i < 3; i++)
  {
    display.drawFastHLine(cx - halfWings, cy-1+i, ((wingspan/2)-radius), SSD1306_INVERSE);
    display.drawFastHLine(cx + radius+1, cy-1+i, ((wingspan/2)-radius), SSD1306_INVERSE);
  }
}


// ===== UI =====
void refrechPos(int roll, int pitch, int yaw)
{
  refreshCercle(roll, pitch);
  rollText.draw(roll);
  pitchText.draw(pitch);
  yawText.draw(yaw);
  String direction = getDirection(yaw);
  display.fillRect(105, 45, 30, 10, SSD1306_BLACK);
  display.setCursor(105, 45);
  display.print(direction);
  drawPlane(10, 32);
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
  creatCenterCercle();
  makeStaticTextZone(0, 0, "Roll");
  makeStaticTextZone(98, 0, "Pitch");
  makeStaticTextZone(0, 45, "Yaw");
  display.display();
}
