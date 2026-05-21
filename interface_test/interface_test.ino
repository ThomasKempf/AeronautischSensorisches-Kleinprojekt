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



void refreshExtCercle(float actualAngle)
{
  float a1,a0;
  if (actualAngle >= PI)
  {
    a1 = actualAngle;
    a0 = actualAngle - PI;
  }
  else
  {
    a0 = actualAngle;
    a1 = actualAngle + PI;
  }

  int8_t cxn = center[0] - extRadius;
  int8_t cxp = center[0] + extRadius;
  int8_t cyn = center[1] - extRadius;
  int8_t cyp = center[1] + extRadius;
  for (uint8_t x = cxn; x <= cxp; x++)
  {
    for (uint8_t y = cyn; y <= cyp; y++)
    {
      // difference entre pixel et le centre
      int8_t dx = x - center[0]; 
      int8_t dy = center[1] - y;
      // distance par rapport au centre
      float dist = sqrt(dx * dx + dy * dy);
      if (dist >= (intRadius+1) && dist <= (extRadius-1)) // si dans l'anneau
      {
        float angle = atan2(dy, dx);
        if (angle < 0)
          angle += 2 * PI;
        // angle opposé
        float angleOpp = angle + PI;
        if (angleOpp >= 2 * PI)
          angleOpp -= 2 * PI;
        if(angle >= a0 && angle <= a1)
        {
          display.drawPixel(x, y, SSD1306_WHITE);
        }
        else
        {
          display.drawPixel(x, y, SSD1306_BLACK);
        }
      }
    }
  }
}





void setup()
{
  Serial.begin(250000);

  if (!display.begin(SSD1306_SWITCHCAPVCC))
  {
    Serial.println("Erreur OLED");
    while (1);
  }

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
  int old = 0;
  for (int8_t i = 0; i <= 360; i++)
  {
  refreshExtCercle(old*10* PI / 180.0);  // exemple
  display.display();
  old = i;
  }

}




