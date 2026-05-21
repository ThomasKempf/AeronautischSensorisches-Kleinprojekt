#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_CS   10
#define OLED_DC   9
#define OLED_RESET 8

Adafruit_SSD1306 display(128, 64, &SPI, OLED_DC, OLED_RESET, OLED_CS);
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
  display.display();
}

void loop()
{
}