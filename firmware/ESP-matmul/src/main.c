#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_attr.h"
EXT_RAM_BSS_ATTR
float A[128][128];
EXT_RAM_BSS_ATTR
float B[128][128];
EXT_RAM_BSS_ATTR
float C[128][128];

void mult(int n, float x[n][n], float y[n][n], float z[n][n])
{
    int i, j, k;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            z[i][j] = 0;
        }
        for (k = 0; k < n; k++)
        {
            for (j = 0; j < n; j++)
            {
                z[i][j] += x[i][k] * y[k][j];
            }
        }
    }
}

void app_main(void)
{
    vTaskDelay(500);
    printf("\nHi\n");
    printf("%p", A);
    int i, j, p;
    for (i = 0; i < 128; i++)
    {
        for (j = 0; j < 128; j++)
        {
            A[i][j] = i + j;
            B[i][j] = i + j;
        }
    }

    for (p = 0; p < 10; p++)
    {
        int64_t start = esp_timer_get_time();
        mult(128, A, B, C);
        int64_t end = esp_timer_get_time();
        printf("%" PRId64
               "\n",
               end - start);
    }
    printf("%f\n", C[0][0]);
}
