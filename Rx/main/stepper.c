#include "stepper.h"
#include "driver/gpio.h"
#include "driver/mcpwm.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define STEP_PIN 18
#define DIR_PIN  21
#define EN_PIN   20

static uint32_t step_delay_us = 1000;
static bool is_running = false;

void stepper_init()
{
    gpio_set_direction(STEP_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(DIR_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(EN_PIN, GPIO_MODE_OUTPUT);
    
    gpio_set_level(EN_PIN, 0);  // Enable driver
    gpio_set_level(STEP_PIN, 0);
}

void stepper_rotate(int steps, int dir, int speed_us)
{
    gpio_set_level(DIR_PIN, dir);
    
    for(int i = 0; i < steps; i++)
    {
        gpio_set_level(STEP_PIN, 1);
        esp_rom_delay_us(speed_us / 2);  // 50% duty cycle
        
        gpio_set_level(STEP_PIN, 0);
        esp_rom_delay_us(speed_us / 2);
        
        // Allow RTOS to switch tasks every 100 steps
        if(i % 100 == 0) {
            taskYIELD();  // Let other tasks run
        }
    }
}

// Better: Use MCPWM for hardware-timed pulses
void stepper_rotate_with_mcpwm(int steps, int dir, int freq_hz)
{
    // MCPWM initialization code here...
    // This gives accurate frequency without blocking
}