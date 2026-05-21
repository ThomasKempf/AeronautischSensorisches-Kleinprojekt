#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_CS   10
#define OLED_DC   9
#define OLED_RESET 8

Adafruit_SSD1306 display(128, 64, &SPI, OLED_DC, OLED_RESET, OLED_CS);

void setup()
{
  Serial.begin(250000);

  if (!display.begin(SSD1306_SWITCHCAPVCC))
  {
    Serial.println("Erreur OLED");
    while (1);
  }

  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  display.println("Nano OK");
  display.display();
}

void loop()
{
}