#ifndef STATE_H
#define STATE_H

enum CatState
{
    IDLE,
    SLEEP,
    DIZZY,
    HAPPY,
    SAD,
    COOL,
    MUSTACHE
};

void initState();

void setState(CatState newState);

CatState getState();

void updateState();

#endif