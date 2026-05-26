#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_CS   10
#define OLED_DC   9
#define OLED_RESET 8

Adafruit_SSD1306 display(128, 64, &SPI, OLED_DC, OLED_RESET, OLED_CS);

class TextZone
{
  private:
    uint8_t x, y;
    uint8_t width, height;
    uint8_t size;

  public:
    TextZone(uint8_t _x, uint8_t _y, uint8_t _w, uint8_t _h, uint8_t _size)
    {
      x = _x;
      y = _y;
      width = _w;
      height = _h;
      size = _size;
    }

    void draw(const String &text)
    {
      // effacer uniquement la zone
      display.fillRect(x, y, width, height, SSD1306_BLACK);
      // écrire le texte
      display.setCursor(x, y);
      display.setTextSize(size);
      display.setTextColor(SSD1306_WHITE);
      display.print(text);
    }
};

TextZone rollTitle(0, 0, 30, 10, 1);
TextZone rollText(0, 12, 30, 10, 1);
TextZone pitchTitle(98, 0, 30, 10, 1);
TextZone pitchText(98, 12, 30, 10, 1);
TextZone yawTitle(0, 45, 30, 10, 1);
TextZone yawText(0, 55, 30, 10, 1);
TextZone magnetTitle(92, 55, 30, 10, 1);
TextZone magnetText(105, 45, 30, 10, 1);
uint8_t center[2] = {64,32};
uint8_t extRadius = 30, intRadius = 20;
// OPTIMISATION refreshExtCercle
int8_t cxn = center[0] - extRadius;
int8_t cxp = center[0] + extRadius;
int8_t cyn = center[1] - extRadius;
int8_t cyp = center[1] + extRadius;
int32_t ext2 = (extRadius-1) * (extRadius-1);
int32_t int2 = (intRadius+1) * (intRadius+1);
int32_t intMini2 = (intRadius-1) * (intRadius-1);
float PI2 = (2 * PI);


void drawHalfCircleHorizontal(uint8_t cx, uint8_t cy, uint8_t r)
{
  for (int y = -r; y <= 0; y++)  // moitié haute
  {
    uint8_t xSpan = sqrt(r * r - y * y);
    display.drawFastHLine(cx - xSpan, cy + y, 2 * xSpan, SSD1306_WHITE);
  }
}


void creatCenterCercle()
{
  display.drawCircle(center[0], center[1], extRadius, SSD1306_WHITE); // cercle exterieur
  drawHalfCircleHorizontal(center[0], center[1], extRadius+1); // demi cercle plein
  display.drawCircle(center[0], center[1], intRadius, SSD1306_INVERSE); // cercle interieux
}



void refreshCercle(float roll, float pitch)// pitch (-pi,pi)
{
  float rx = cos(roll);
  float ry = sin(roll);
  // calc pitch
  float lengPitch = intRadius*sin(pitch);
  int16_t centerPitchX = center[0] + lengPitch*ry;
  int16_t centerPitchY = center[1] + lengPitch*rx;
  display.drawPixel(centerPitchX, centerPitchY, SSD1306_INVERSE);
  // ✅ initialisation X
  int8_t dx = cxn - center[0];
  int16_t dx2 = dx * dx;
  for (uint8_t x = cxn; x <= cxp; x++)
  {
    // ✅ initialisation Y pour chaque colonne
    int8_t dy = center[1] - cyn;
    int16_t dy2 = dy * dy;
    for (uint8_t y = cyn; y <= cyp; y++)
    {
      int16_t dist2 = dx2 + dy2;
      if (dist2 < intMini2)
      {
        // ✅ vecteur depuis le point pivot (point vert)
        int16_t dxp = x - centerPitchX;
        int16_t dyp = centerPitchY - y;
        // ✅ produit vectoriel
        float cross = dxp * ry - dyp * rx;
        if (cross >= 0)
          display.drawPixel(x, y, SSD1306_BLACK);
        else
          display.drawPixel(x, y, SSD1306_WHITE);
      }
      else if (dist2 >= int2 && dist2 <= ext2)
      {
        // refrech extern cercle
        int16_t cross = dx * ry - dy * rx;
        if (cross >= 0)
          display.drawPixel(x, y, SSD1306_BLACK);
        else
          display.drawPixel(x, y, SSD1306_WHITE);
      }
      dy--;  
      dy2 += -2 * (dy + 1) + 1;
    }
    // ✅ mise à jour X (avance)
    dx++;
    dx2 += 2 * dx - 1;
  }
}

void refrechPos(float roll, float pitch, float yaw)
{
  rollText.draw(String((int)(roll * 180.0 / PI)));
  pitchText.draw(String((int)(pitch * 180.0 / PI)));
  yawText.draw(String((int)(yaw * 180.0 / PI)));
  refreshCercle(roll,pitch);  // exemple
  display.display();
}


void setup()
{
  Serial.begin(250000);

  if (!display.begin(SSD1306_SWITCHCAPVCC))
  {
    Serial.println("Erreur OLED");
    while (1);
  }
  //display
  display.clearDisplay();
  creatCenterCercle();
  rollTitle.draw("Roll");
  rollText.draw("360");
  pitchTitle.draw("Pitch");
  pitchText.draw("360");
  yawTitle.draw("Yaw");
  yawText.draw("360");
  magnetTitle.draw("Compas");
  magnetText.draw("N");
  display.display();

}

void loop()
{
  for (int16_t i = 0; i <= 360; i++)
  {
    float j = (25)* PI / 180;
    refreshCercle(i* PI / 180.0,j);  // exemple
    display.display();
  }
}




