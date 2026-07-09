#include <Wire.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "config.h"
#include "display.h"
#include "animation.h"
#include "state.h"
#include "mpu.h"
#include "timer.h"
#include "personality.h"
#include "sleep_manager.h"

//====================================================
// OLED
//====================================================

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    OLED_RESET);

//====================================================
// Global Variables
//====================================================

unsigned long nextBlink = 0;
unsigned long lastExpression = 0;
unsigned long nextExpression = 10000;
unsigned long lastInteraction = 0;

//====================================================
// Future Functions
//====================================================


void setup()
{
    Serial.begin(115200);

    esp_sleep_wakeup_cause_t wakeReason =
    esp_sleep_get_wakeup_cause();

    Wire.begin(I2C_SDA, I2C_SCL);

    pinMode(WAKE_BUTTON_PIN, INPUT_PULLUP);

    if(!display.begin(SSD1306_SWITCHCAPVCC,0x3C))
    {
        while(true);
    }

    display.ssd1306_command(SSD1306_DISPLAYON);



    display.clearDisplay();
    display.display();

    
    initMPU();
    initState();

    lastInteraction = millis();

    if (wakeReason == ESP_SLEEP_WAKEUP_GPIO)
{
    drawOval();
    display.display();

    delay(150);

    startBlink();

    while(animationRunning())
    {
        updateAnimation();
        delay(20);
    }

    drawIdle();
    display.display();

    lastInteraction = millis();
}

    randomSeed(analogRead(0));

    nextBlink = millis() + random(3000,7000);

    lastExpression = millis();
    nextExpression = random(8000,18000);
}

void loop()
{
    updateMPU();          // Read MPU6500

    if (isShaking())
{
    lastInteraction = millis();
}

    if(getState()==IDLE &&
   !animationRunning() &&
   millis()>nextBlink)
{
    startBlink();

    nextBlink = millis()+random(3000,7000);
}

if(getState() == IDLE && !animationRunning())
{
    updateBreathing();
}

    updateState();        // Decide Catty's state
    updatePersonality();
    updateAnimation();    // Advance animation frames
    updateSleepingZ();



    
}
