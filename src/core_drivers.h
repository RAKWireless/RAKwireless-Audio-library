#ifndef CORE_DRIVERS_H
#define CORE_DRIVERS_H

// The RAK3112 can be defined in Arduino.h. C files do not need that, and the one of the
// Mbed core does not compile as C.
#ifdef __cplusplus
#include <Arduino.h>
#endif

// The RAK4631 and RAK11200 board packages for the Arduino IDE bring RAK's PDM
// and I2S libraries. The cores that PlatformIO uses do not have them, or have
// other libraries with the same file names and a different API. This library has
// a copy of RAK's drivers for those cores only: using it with the board packages
// as well would define PDM and I2S twice.
#if defined(PLATFORMIO)
  #if defined(ARDUINO_ARCH_NRF52)
    #define AUDIO_DRIVERS_NRF52
  #elif defined(ARDUINO_ARCH_ESP32) && !defined(_VARIANT_RAK3112_) && !defined(ARDUINO_RAKWIRELESS_RAK3112)
    #define AUDIO_DRIVERS_ESP32
  #endif
#endif

#endif
