#ifndef MPU_H
#define MPU_H

void initMPU();
void updateMPU();

bool isShaking();
bool isSleeping();

int getShakeLevel();

#endif