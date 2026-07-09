#include "display.h"
#include "sprites.h"

static void drawSprite(const unsigned char *bmp, int offsetY = 0)
{
    display.clearDisplay();

    //display.drawLine(0,15,128,15,SSD1306_WHITE);

    display.drawBitmap(
        19,
        16 + offsetY,
        bmp,
        76,
        48,
        SSD1306_WHITE);

    display.display();
}

// New: draw at an X offset
static void drawSpriteOffset(const unsigned char *bmp, int offsetX)
{
    display.clearDisplay();
    //display.drawLine(0,15,128,15,SSD1306_WHITE);
    display.drawBitmap(19 + offsetX,16,bmp,76,48,SSD1306_WHITE);
    display.display();
}

void drawSleep(){drawSprite(image_idle_bits);}

void drawSleepWithZ(int x, int y)
{
    drawSleep();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(x, y);
    display.print("z");

    display.display();
}

void drawDizzy(){drawSprite(image_sleep_bits);}
void drawOval(){drawSprite(image_triangle_bits);}
void drawSad(){drawSprite(image_oval_bits);}
void drawMustache(){drawSprite(image_happy_bits);}
void drawHappy(){drawSprite(image_sad_bits);}
void drawTriangle(){drawSprite(image_dizzy_bits);}
void drawIdle(){drawSprite(image_cool_bits);}
void drawCool(){drawSprite(image_mustache_bits);}

// New wobble renderer
void drawDizzyOffset(int offsetX)
{
    drawSpriteOffset(image_sleep_bits, offsetX);
}

void drawIdleBreathing(int offsetY)
{
    drawSprite(image_cool_bits, offsetY);
}