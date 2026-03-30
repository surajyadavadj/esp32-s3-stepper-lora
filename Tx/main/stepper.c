#include "stepper.h"
#include "driver/gpio.h"
#include "esp_rom_sys.h" 
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define STEP_PIN 18
#define DIR_PIN  19
#define EN_PIN   21
void stepper_init()
{
    gpio_set_direction(STEP_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(DIR_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(EN_PIN, GPIO_MODE_OUTPUT);

    gpio_set_level(EN_PIN, 0); // enable driver
}

void stepper_rotate(int steps, int dir)
{
    gpio_set_level(DIR_PIN, dir);

    for(int i = 0; i < steps; i++)
    {
        gpio_set_level(STEP_PIN, 1);
        esp_rom_delay_us(500);

        gpio_set_level(STEP_PIN, 0);
        esp_rom_delay_us(500);
    }
}