#include <Wire.h>
#include <Arduino.h>
#include "mpu.h"

#define MPU_ADDR 0x68

// Raw accelerometer
int16_t ax, ay, az;

int shakeLevel = 0;

// Motion state
bool sleeping = false;
bool shaking = false;

unsigned long lastMotion = 0;

int16_t lastAx = 0;
int16_t lastAy = 0;
int16_t lastAz = 0;

bool firstReading = true;


//------------------------------------------------

void writeReg(uint8_t reg, uint8_t value)
{
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

uint8_t readReg(uint8_t reg)
{
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    Wire.endTransmission(false);

    Wire.requestFrom(MPU_ADDR, (uint8_t)1);

    if(Wire.available())
        return Wire.read();

    return 0;
}

void initMPU()
{

    lastMotion = millis();
}

//------------------------------------------------

void readAccel()
{
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);

    Wire.requestFrom(MPU_ADDR,6,true);

    ax = Wire.read()<<8 | Wire.read();
    ay = Wire.read()<<8 | Wire.read();
    az = Wire.read()<<8 | Wire.read();
}

//------------------------------------------------

void updateMPU()
{
    readAccel();

    int delta = 0;

if(firstReading)
{
    lastAx = ax;
    lastAy = ay;
    lastAz = az;

    firstReading = false;
}

delta =
abs(ax-lastAx)+
abs(ay-lastAy)+
abs(az-lastAz);

lastAx = ax;
lastAy = ay;
lastAz = az;

//------------------------------------------------
// Shake Detection
//------------------------------------------------

shakeLevel = 0;

if(delta > 3000 && delta <= 4000)
{
    shakeLevel = 1;      // Gentle movement
}
else if(delta > 4000 && delta <= 50000)
{
    shakeLevel = 2;      // Medium shake
}
else if(delta > 50000)
{
    shakeLevel = 3;      // Violent shake
}

if(shakeLevel > 0)
{
    shaking = true;
    sleeping = false;
    lastMotion = millis();
}
else
{
    shaking = false;

    if(millis() - lastMotion > 30000)
    {
        sleeping = true;
    }
}
}
//------------------------------------------------

bool isSleeping()
{
    return sleeping;
}

bool isShaking()
{
    return shaking;
}

int getShakeLevel()
{
    return shakeLevel;
}