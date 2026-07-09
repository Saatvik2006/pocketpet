#ifndef DISPLAY_H
#define DISPLAY_H
#include <Adafruit_SSD1306.h>
extern Adafruit_SSD1306 display;
void drawIdle();
void drawSleep();
void drawTriangle();
void drawOval();
void drawHappy();
void drawSad();
void drawDizzy();
void drawCool();
void drawMustache();
void drawDizzyOffset(int offsetX);
void drawIdleBreathing(int offsetY);
void drawSleepWithZ(int x, int y);
#endif