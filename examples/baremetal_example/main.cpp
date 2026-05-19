/*
 * TinyGPS++ on bare-metal (no OS, no Arduino)
 *
 * Build with -DTINYGPS_BARE_METAL. Call tinygps_millis_tick() once per ms from SysTick.
 * Or: tinygps_millis_set_provider(HAL_GetTick) and skip the counter (STM32 HAL).
 */

#include "TinyGPS++.h"

extern "C" void SysTick_Handler(void)
{
  tinygps_millis_tick();
}

static TinyGPSPlus gps;

extern "C" void uart_gps_poll(void)
{
  /* int c = uart_read(); if (c >= 0) gps.encode((char)c); */
  (void)gps;
}

int main(void)
{
  /* tinygps_millis_set_provider(HAL_GetTick); */

  for (;;)
  {
    uart_gps_poll();
  }
}
