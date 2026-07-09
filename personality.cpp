#include <Arduino.h>

#include "personality.h"

#include "animation.h"
#include "state.h"

extern unsigned long lastExpression;
extern unsigned long nextExpression;

void updatePersonality()
{
    if(getState() != IDLE)
        return;

    if(animationRunning())
        return;

    if(millis() - lastExpression < nextExpression)
        return;

    lastExpression = millis();
    nextExpression = random(8000,18000);

    int r = random(100);

    if(r < 50)
    {
        startHappy();
    }
    else if(r < 80)
    {
        startCool();
    }
    else
    {
        startMustache();
    }
}