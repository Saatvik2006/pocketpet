#include "animation.h"
#include "display.h"
#include "timer.h"
#include "state.h"
AnimationType currentAnimation = ANIM_NONE;

int animationFrame = 0;
unsigned long animationTimer = 0;

//------------------------------------------------

bool animationRunning()
{
    return currentAnimation != ANIM_NONE;


}

//------------------------------------------------

void startBlink()
{
    currentAnimation = ANIM_BLINK;
    animationFrame = 0;
    animationTimer = millis();
}

void startWakeUp()
{
    currentAnimation = ANIM_WAKEUP;
    animationFrame = 0;
    animationTimer = millis();
}

void startRecover()
{
    currentAnimation = ANIM_RECOVER;
    animationFrame = 0;
    animationTimer = millis();
}

void startHappy()
{
    currentAnimation = ANIM_HAPPY;
    animationFrame = 0;
    animationTimer = millis();
}

void startSad()
{
    currentAnimation = ANIM_SAD;
    animationFrame = 0;
    animationTimer = millis();
}

void startCool()
{
    currentAnimation = ANIM_COOL;
    animationFrame = 0;
    animationTimer = millis();
}

void startMustache()
{
    currentAnimation = ANIM_MUSTACHE;
    animationFrame = 0;
    animationTimer = millis();
}

//------------------------------------------------
// NEW
//------------------------------------------------

void updateDizzyWobble()
{
    static unsigned long lastFrame = 0;
    static int frame = 0;

    if(millis() - lastFrame < 70)
        return;

    lastFrame = millis();

    switch(frame)
    {
        case 0: drawDizzyOffset(0);  break;
        case 1: drawDizzyOffset(-2); break;
        case 2: drawDizzyOffset(2);  break;
        case 3: drawDizzyOffset(-4); break;
        case 4: drawDizzyOffset(4);  break;
        case 5: drawDizzyOffset(-2); break;
        case 6: drawDizzyOffset(2);  break;
    }

    frame++;

    if(frame >= 7)
        frame = 0;
}

void updateBreathing()
{
    static unsigned long lastFrame = 0;
    static int frame = 0;

    if(millis() - lastFrame < 500)
        return;

    lastFrame = millis();

    switch(frame)
    {
        case 0:
            drawIdleBreathing(0);
            break;

        case 1:
            drawIdleBreathing(1);
            break;

        case 2:
            drawIdleBreathing(2);
            break;

        case 3:
            drawIdleBreathing(1);
            break;
    }

    frame++;

    if(frame >= 4)
        frame = 0;
}
//------------------------------------------------

void updateAnimation()
{
    if(currentAnimation == ANIM_NONE)
        return;

    switch(currentAnimation)
    {

        //------------------------------------------------
        // BLINK
        //------------------------------------------------

        case ANIM_BLINK:

            if(animationFrame == 0)
            {
                drawSleep();
                animationFrame++;
                animationTimer = millis();
            }

            else if(animationFrame == 1 && elapsed(animationTimer,90))
            {
                drawIdle();
                currentAnimation = ANIM_NONE;
            }

            break;

        //------------------------------------------------
        // WAKE UP
        //------------------------------------------------

        case ANIM_WAKEUP:

            if(animationFrame == 0)
            {
                drawSleep();
                animationFrame++;
                animationTimer = millis();
            }

            else if(animationFrame == 1 && elapsed(animationTimer,250))
            {
                drawOval();
                animationFrame++;
                animationTimer = millis();
            }

            else if(animationFrame == 2 && elapsed(animationTimer,120))
            {
                drawIdle();
                currentAnimation = ANIM_NONE;
            }

            break;

        //------------------------------------------------
        // RECOVER
        //------------------------------------------------

        case ANIM_RECOVER:

            if(animationFrame == 0)
            {
                drawTriangle();
                animationFrame++;
                animationTimer = millis();
            }

            else if(animationFrame == 1 && elapsed(animationTimer,500))
            {
                drawIdle();
                currentAnimation = ANIM_NONE;
            }

            break;

        //------------------------------------------------
        // HAPPY
        //------------------------------------------------

        case ANIM_HAPPY:

            if(animationFrame == 0)
            {
                drawHappy();
                animationFrame++;
                animationTimer = millis();
            }

            else if(animationFrame == 1 && elapsed(animationTimer,1200))
            {
                drawIdle();
                currentAnimation = ANIM_NONE;
            }

            break;

        //------------------------------------------------
        // SAD
        //------------------------------------------------

        case ANIM_SAD:

    if(animationFrame == 0)
    {
        drawSad();

        animationFrame++;
        animationTimer = millis();
    }

    else if(animationFrame == 1 && elapsed(animationTimer,1200))
    {
        drawIdle();

        currentAnimation = ANIM_NONE;
    }

    break;

        //------------------------------------------------
        // COOL
        //------------------------------------------------

        case ANIM_COOL:

            if(animationFrame == 0)
            {
                drawCool();
                animationFrame++;
                animationTimer = millis();
            }

            else if(animationFrame == 1 && elapsed(animationTimer,2000))
            {
                drawIdle();
                currentAnimation = ANIM_NONE;
            }

            break;

        //------------------------------------------------
        // MUSTACHE
        //------------------------------------------------

        case ANIM_MUSTACHE:

            if(animationFrame == 0)
            {
                drawMustache();
                animationFrame++;
                animationTimer = millis();
            }

            else if(animationFrame == 1 && elapsed(animationTimer,2000))
            {
                drawIdle();
                currentAnimation = ANIM_NONE;
            }

            break;

        default:
            break;
    }

}

void updateSleepingZ()
{
    static unsigned long lastFrame = 0;
    static byte frame = 0;

    if(getState() != SLEEP)
        return;

    if(millis() - lastFrame < 350)
        return;

    lastFrame = millis();

    switch(frame)
{
    case 0:
        drawSleep();

        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(98,40);
        display.print("z");
        display.display();
        break;

    case 1:
        drawSleep();

        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(102,38);
        display.print("zz");
        display.display();
        break;

    case 2:
        drawSleep();

        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(106,36);
        display.print("zzz");
        display.display();
        break;

    case 3:
        drawSleep();
        break;
}

    frame++;

    if(frame >= 4)
        frame = 0;
}