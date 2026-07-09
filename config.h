#ifndef CONFIG_H
#define CONFIG_H

// =========================
// OLED
// =========================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// =========================
// ESP32-C3 Pins
// =========================

#define I2C_SDA 8
#define I2C_SCL 9

// =========================
// MPU6500
// =========================

#define MPU_ADDR 0x68
#define WAKE_BUTTON_PIN 5

// =========================
// Timings
// =========================

const unsigned long SLEEP_TIMEOUT = 30000;
const unsigned long HAPPY_TIME     = 1500;
const unsigned long DIZZY_TIME     = 2500;

#endif