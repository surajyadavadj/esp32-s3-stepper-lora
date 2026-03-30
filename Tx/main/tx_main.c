#include <stdio.h>
#include <string.h>
#include "sx1278.h"
#include "stepper.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main()
{
    lora_init();
    uint8_t rx_buf[64];
    int counter = 0;
    while(1)
    {
        char msg[32];
        printf("CW rotation\n");
        stepper_rotate(200, 1);  // clockwise
        vTaskDelay(pdMS_TO_TICKS(2000));
        printf("CCW rotation\n");
        stepper_rotate(200, 0);  // anti-clockwise

        vTaskDelay(pdMS_TO_TICKS(2000));
        sprintf(msg, "HELLO_%d", counter++);
        lora_send((uint8_t*)msg, strlen(msg));
        printf("TX: %s\n", msg);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}