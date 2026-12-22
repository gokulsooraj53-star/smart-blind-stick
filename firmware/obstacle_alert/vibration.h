// Distance to vibration pattern. Kept free of Arduino calls so it can be tested on its own.
#pragma once
#include <stdint.h>

struct Vibration {
  uint8_t strength;  // PWM, 0 to 255
  uint16_t onMs;
  uint16_t offMs;
};

// cm = 0 means no echo came back, so nothing is in range.
// Closer means stronger and slower pulses, so the zones feel different, not just louder.
inline Vibration vibrationFor(uint16_t cm) {
  if (cm == 0 || cm > 100) return {0, 0, 0};
  if (cm >= 50) return {110, 80, 80};
  if (cm >= 30) return {170, 200, 150};
  return {255, 400, 200};
}

inline bool motorOn(const Vibration &v, uint32_t nowMs) {
  return v.strength > 0 && nowMs % (uint32_t)(v.onMs + v.offMs) < v.onMs;
}

// The middle of the last three readings, so one bad echo doesn't buzz the user.
inline uint16_t middleOf(uint16_t a, uint16_t b, uint16_t c) {
  uint16_t low = a < b ? a : b;
  uint16_t high = a < b ? b : a;
  if (c < low) return low;
  if (c > high) return high;
  return c;
}
