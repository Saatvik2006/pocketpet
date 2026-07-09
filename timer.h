#ifndef TIMER_H
#define TIMER_H

#include <Arduino.h>

// Returns true every "interval" milliseconds
bool every(unsigned long &lastTime, unsigned long interval);

// Returns true once after a delay
bool elapsed(unsigned long startTime, unsigned long interval);

#endif