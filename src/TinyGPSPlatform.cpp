/*
TinyGPS++ platform layer - no Arduino dependency
Copyright (C) 2008-2024 Mikal Hart
*/

#include "TinyGPSPlatform.h"

#ifndef TINYGPS_CUSTOM_MILLIS

#if defined(ARDUINO)
#include <Arduino.h>
#elif defined(TINYGPS_FREERTOS) || defined(FREERTOS) || defined(__FREERTOS__)
#include "FreeRTOS.h"
#include "task.h"
#elif !defined(TINYGPS_BARE_METAL)
#include <chrono>
#endif

#if defined(TINYGPS_BARE_METAL) && !defined(TINYGPS_BARE_METAL_EXTERNAL_COUNT)
volatile uint32_t tinygps_millis_count = 0;
#endif

static tinygps_millis_provider_t s_millis_provider;

void tinygps_millis_set_provider(tinygps_millis_provider_t provider)
{
  s_millis_provider = provider;
}

uint32_t tinygps_millis(void)
{
  if (s_millis_provider)
    return s_millis_provider();

#if defined(ARDUINO)
  return (uint32_t)::millis();

#elif defined(TINYGPS_FREERTOS) || defined(FREERTOS) || defined(__FREERTOS__)
  return (uint32_t)((uint64_t)xTaskGetTickCount() * 1000ULL / configTICK_RATE_HZ);

#elif defined(TINYGPS_BARE_METAL)
  return tinygps_millis_count;

#else
  static const auto start = std::chrono::steady_clock::now();
  const auto now = std::chrono::steady_clock::now();
  return (uint32_t)std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();
#endif
}

#endif
