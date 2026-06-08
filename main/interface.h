#ifndef INTERFACE_H
#define INTERFACE_H

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ===== DISPLAY =====
extern Adafruit_SSD1306 display;

// ===== CLASS =====

class TextZone
{
  private:
    uint8_t x, y;
    uint8_t width, height;
    uint8_t size;

  public:
    TextZone(uint8_t _x, uint8_t _y, uint8_t _w, uint8_t _h);

    void draw( const int &text);
};


// ===== OBJECTS =====
extern TextZone rollTitle;
extern TextZone rollText;
extern TextZone pitchTitle;
extern TextZone pitchText;
extern TextZone yawTitle;
extern TextZone yawText;
extern TextZone magnetTitle;
extern TextZone magnetText;

// ===== DATA =====
extern uint8_t center[2];
extern uint8_t extRadius;
extern uint8_t intRadius;

extern int8_t cxn;
extern int8_t cxp;
extern int8_t cyn;
extern int8_t cyp;

extern int32_t ext2;
extern int32_t int2;
extern int32_t intMini2;

extern float PI2;

// ===== FONCTIONS =====
void makeStaticTextZone(uint8_t x, uint8_t y, const String &text);
void drawHalfCircleHorizontal(uint8_t cx, uint8_t cy, uint8_t r);
void creatCenterCercle();
void refreshCercle(float roll, float pitch);
void drawPlane(uint8_t diameter, uint8_t wingspan);
void refrechPos(int roll, int pitch, int yaw);
void refreshCompass(int yaw);

// init
void initDisplay();

#endif