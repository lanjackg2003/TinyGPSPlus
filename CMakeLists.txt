cmake_minimum_required(VERSION 3.14)
project(TinyGPSPlus VERSION 1.1.0 LANGUAGES CXX)

add_library(TinyGPSPlus STATIC
  src/TinyGPS++.cpp
  src/TinyGPSPlatform.cpp
)

target_include_directories(TinyGPSPlus PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
  $<INSTALL_INTERFACE:include>
)

target_compile_features(TinyGPSPlus PUBLIC cxx_std_11)

# FreeRTOS: pass -DTINYGPS_FREERTOS and link your FreeRTOS target, e.g.:
#   target_compile_definitions(TinyGPSPlus PUBLIC TINYGPS_FREERTOS)
#   target_link_libraries(TinyGPSPlus PUBLIC freertos_kernel)

# Custom millis(): define TINYGPS_CUSTOM_MILLIS and provide tinygps_millis() in your app.
# Bare-metal: -DTINYGPS_BARE_METAL and call tinygps_millis_tick() from SysTick each ms.

option(TINYGPS_FREERTOS "Use FreeRTOS xTaskGetTickCount for millis()" OFF)
option(TINYGPS_BARE_METAL "Use volatile tinygps_millis_count updated from SysTick" OFF)

if(TINYGPS_FREERTOS)
  target_compile_definitions(TinyGPSPlus PUBLIC TINYGPS_FREERTOS)
elseif(TINYGPS_BARE_METAL)
  target_compile_definitions(TinyGPSPlus PUBLIC TINYGPS_BARE_METAL)
endif()

install(TARGETS TinyGPSPlus ARCHIVE DESTINATION lib)
install(FILES
  src/TinyGPS++.h
  src/TinyGPSPlus.h
  src/TinyGPSPlatform.h
  DESTINATION include
)
