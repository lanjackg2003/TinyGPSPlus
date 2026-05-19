# TinyGPSPlus

A customizable NMEA parsing library for embedded and host targets.

TinyGPSPlus parses NMEA data streams from GPS modules. The core library has **no Arduino dependency**: use it on **bare-metal** (SysTick / HAL tick), **FreeRTOS**, with **CMake**, or still via the **Arduino Library Manager** (optional `ARDUINO` build uses `millis()` from the Arduino core).

1.1-beta update: Several pull requests incorporated (or equiv)

* [38](https://github.com/mikalhart/TinyGPSPlus/pull/38) Added Fix Quality and Fix Mode
* [66/109](https://github.com/mikalhart/TinyGPSPlus/pull/66) Fix stringop truncation warning
* [69](https://github.com/mikalhart/TinyGPSPlus/pull/69) Support for non-Arduino platforms
* [88](https://github.com/mikalhart/TinyGPSPlus/pull/88) Slight change to earth radius
* [106](https://github.com/mikalhart/TinyGPSPlus/pull/106) Support all satellite groups

Like its predecessor, TinyGPS, this library provides compact and easy-to-use methods for extracting position, date, time, altitude, speed, and course from consumer GPS devices.

However, TinyGPSPlus’s programmer interface is considerably simpler to use than TinyGPS, and the new library can extract arbitrary data from any of the myriad NMEA sentences out there, even proprietary ones.

See [Arduiniana - TinyGPSPlus](http://arduiniana.org/libraries/tinygpsplus/) for Arduino-oriented documentation.

## Embedded use (no Arduino)

Add `src/TinyGPS++.cpp`, `src/TinyGPSPlatform.cpp`, and include path `src`. Pick **one** time source below, then feed NMEA bytes (UART interrupt, DMA, or poll loop):

### FreeRTOS

Define `TINYGPS_FREERTOS` (CMake: `-DTINYGPS_FREERTOS=ON`). `tinygps_millis()` uses `xTaskGetTickCount()`.

### Bare-metal (no OS)

Define `TINYGPS_BARE_METAL` (CMake: `-DTINYGPS_BARE_METAL=ON`). The library provides `tinygps_millis_count`; call **`tinygps_millis_tick()` once per millisecond** from SysTick or a hardware timer ISR:

```c
#include "TinyGPSPlatform.h"

void SysTick_Handler(void)
{
  tinygps_millis_tick();
}
```

**STM32 HAL:** skip the counter and register HAL at startup:

```c
#include "TinyGPSPlatform.h"
#include "stm32f4xx_hal.h"

void board_init(void)
{
  tinygps_millis_set_provider(HAL_GetTick);
}
```

**Your own tick variable:** define `TINYGPS_BARE_METAL` and `TINYGPS_BARE_METAL_EXTERNAL_COUNT`, provide `volatile uint32_t tinygps_millis_count` in your project, and increment it from your ISR.

### Parse NMEA

```cpp
#include "TinyGPS++.h"

TinyGPSPlus gps;

void on_gps_byte(char c) {
  if (gps.encode(c)) {
    if (gps.location.isValid()) {
      double lat = gps.location.lat();
      double lng = gps.location.lng();
    }
  }
}
```

**Fully custom:** define `TINYGPS_CUSTOM_MILLIS` and implement `uint32_t tinygps_millis(void)` yourself.

**CMake examples:**

```bash
cmake -B build -DTINYGPS_FREERTOS=ON && cmake --build build
cmake -B build -DTINYGPS_BARE_METAL=ON && cmake --build build
```

FreeRTOS builds need `FreeRTOS.h` / `task.h` on the include path.
