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
  uint8_t extRadius = 30, intRadius = 20;
  display.drawCircle(center[0], center[1], extRadius, SSD1306_WHITE); // cercle exterieur
  drawHalfCircleHorizontal(center[0], center[1], extRadius+1); // demi cercle plein
  display.drawCircle(center[0], center[1], intRadius, SSD1306_INVERSE); // cercle interieux
}



void drawTextXY(int x, int y, int size, const char* text)
{
  display.setCursor(x, y);
  display.setTextSize(size);
  display.setTextColor(SSD1306_WHITE);
  display.print(text);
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
}