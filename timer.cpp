#include "timer.h"

bool every(unsigned long &lastTime, unsigned long interval)
{
    unsigned long now = millis();

    if (now - lastTime >= interval)
    {
        lastTime = now;
        return true;
    }

    return false;
}

bool elapsed(unsigned long startTime, unsigned long interval)
{
    return (millis() - startTime >= interval);
}