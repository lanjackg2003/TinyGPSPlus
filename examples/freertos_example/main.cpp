/*
 * TinyGPS++ on FreeRTOS (no Arduino)
 *
 * Build with CMake, e.g.:
 *   cmake -B build -DTINYGPS_FREERTOS=ON
 *   cmake --build build
 *
 * Link TinyGPSPlus against your FreeRTOS port and UART driver.
 */

#include "TinyGPS++.h"
#include "FreeRTOS.h"
#include "task.h"

static TinyGPSPlus gps;

extern "C" void gps_uart_task(void *pvParameters)
{
  (void)pvParameters;
  for (;;)
  {
    // Replace with your UART read (one byte per call):
    // int c = uart_read_byte();
    // if (c >= 0) gps.encode((char)c);

    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

extern "C" void app_main(void)
{
  xTaskCreate(gps_uart_task, "gps", 2048, NULL, 2, NULL);
  vTaskStartScheduler();
}
