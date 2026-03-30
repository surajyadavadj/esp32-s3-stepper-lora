#include <stdio.h>
#include <string.h>
#include "stepper.h"
#include "sx1278.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main()
{
    stepper_init();

    while(1)
    {
        printf("CW rotation\n");
        stepper_rotate(2000, 1, 10);   // speed = 100us
        vTaskDelay(pdMS_TO_TICKS(5000));

        printf("CCW rotation\n");
        stepper_rotate(2000, 0, 10);
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
