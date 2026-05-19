/*
TinyGPS++ platform layer - no Arduino dependency
Copyright (C) 2008-2024 Mikal Hart
*/

#ifndef TinyGPSPlatform_h
#define TinyGPSPlatform_h

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Milliseconds since boot (wraps ~49 days). */
uint32_t tinygps_millis(void);

/**
 * Optional runtime time source (bare-metal HAL_GetTick, etc.).
 * When set, called before any compile-time backend below.
 */
typedef uint32_t (*tinygps_millis_provider_t)(void);
void tinygps_millis_set_provider(tinygps_millis_provider_t provider);

#if defined(TINYGPS_BARE_METAL) && !defined(TINYGPS_BARE_METAL_EXTERNAL_COUNT)
/** Increment once per millisecond from SysTick or a timer ISR (bare-metal only). */
extern volatile uint32_t tinygps_millis_count;
static inline void tinygps_millis_tick(void) { tinygps_millis_count++; }
#endif

#ifdef __cplusplus
}
#endif

#ifndef TINYGPS_CUSTOM_MILLIS
#define millis() tinygps_millis()
#endif

#endif
