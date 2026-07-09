#include <esp_sleep.h>
#include "config.h"
#include "display.h"

void sleepNow()
{
    display.ssd1306_command(SSD1306_DISPLAYOFF);

    display.display();

    delay(100);

    esp_deep_sleep_enable_gpio_wakeup(
        BIT(WAKE_BUTTON_PIN),
        ESP_GPIO_WAKEUP_GPIO_LOW
    );

    esp_deep_sleep_start();
}