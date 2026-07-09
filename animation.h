#ifndef ANIMATION_H
#define ANIMATION_H

enum AnimationType
{
    ANIM_NONE,
    ANIM_BLINK,
    ANIM_WAKEUP,
    ANIM_RECOVER,
    ANIM_HAPPY,
    ANIM_COOL,
    ANIM_MUSTACHE,
    ANIM_SAD
};

void startBlink();
void startWakeUp();
void startRecover();
void startHappy();
void startCool();
void startMustache();
void startSad();

void updateAnimation();

bool animationRunning();

void updateDizzyWobble();

void updateBreathing();

void updateSleepingZ();

#endif