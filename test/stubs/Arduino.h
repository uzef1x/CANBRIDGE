// Host-test stand-in for <Arduino.h>: only what the translation layers use.
#pragma once
#include <stdint.h>

inline uint32_t millis() { return 0; }
