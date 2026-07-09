#include "state.h"

#include "display.h"
#include "animation.h"
#include "mpu.h"
#include "sleep_manager.h"

CatState currentState = IDLE;
static unsigned long sleepTimer = 0;

//----------------------------------------

void initState()
{
    currentState = IDLE;
    drawIdle();
}

//----------------------------------------

CatState getState()
{
    return currentState;
}

//----------------------------------------

void setState(CatState newState)
{
    if (currentState == newState)
        return;

    currentState = newState;

    if(newState != SLEEP)
    sleepTimer = 0;

    switch (currentState)
    {
        case IDLE:
            drawIdle();
            break;

        case SLEEP:
            drawSleep();
            break;

        case DIZZY:
            drawDizzy();
            break;

        case HAPPY:
            drawHappy();
            break;

        case SAD:
            drawSad();
            break;

        case COOL:
            drawCool();
            break;

        case MUSTACHE:
            drawMustache();
            break;
    }
}

//----------------------------------------

void updateState()
{
    switch (currentState)
    {
        //--------------------------------------------------
        // IDLE
        //--------------------------------------------------

        case IDLE:
{
    int level = getShakeLevel();

    if(level == 1)
    {
        startHappy();
        setState(HAPPY);
        return;
    }

    if(level == 2)
    {
        setState(DIZZY);
        return;
    }

    if(level == 3)
    {
        startSad();
        setState(SAD);
        return;
    }

    if(isSleeping())
    {
        setState(SLEEP);
        return;
    }

    break;
}

        //--------------------------------------------------
        // SLEEP
        //--------------------------------------------------

        case SLEEP:

    if(sleepTimer == 0)
        sleepTimer = millis();

    updateSleepingZ();

    if(millis() - sleepTimer > 15000)
    {
        sleepNow();
    }

    if(!isSleeping())
    {
        sleepTimer = 0;
        startWakeUp();
        setState(IDLE);
    }

    break;

        //--------------------------------------------------
        // DIZZY
        //--------------------------------------------------

        case DIZZY:

    updateDizzyWobble();

    if(!isShaking())
    {
        startRecover();
        currentState = IDLE;
        return;
    }

    break;

        //--------------------------------------------------

        case HAPPY:

    if(!animationRunning())
    {
        setState(IDLE);
    }

    break;

case SAD:

    if(!animationRunning())
    {
        setState(IDLE);
    }

    break;

case COOL:

    if(!animationRunning())
    {
        setState(IDLE);
    }

    break;

case MUSTACHE:

    if(!animationRunning())
    {
        setState(IDLE);
    }

    break;
    }
}