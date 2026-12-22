// Checks the logic while compiling: if this file compiles, every check passed.
// g++ -std=c++20 -fsyntax-only firmware/test/logic_test.cpp
#include <stdint.h>
#define inline constexpr
#include "../obstacle_alert/vibration.h"
#include "../gps_tracker/nmea.h"
#undef inline

static_assert(vibrationFor(0).strength == 0);
static_assert(vibrationFor(101).strength == 0);
static_assert(vibrationFor(100).strength == 110 && vibrationFor(50).strength == 110);
static_assert(vibrationFor(49).strength == 170 && vibrationFor(30).strength == 170);
static_assert(vibrationFor(29).strength == 255 && vibrationFor(1).strength == 255);
static_assert(motorOn(vibrationFor(10), 399) && !motorOn(vibrationFor(10), 400) && motorOn(vibrationFor(10), 600));
static_assert(!motorOn(vibrationFor(0), 0));

constexpr bool middleWorks() {
  for (uint16_t a = 0; a < 4; a++)
    for (uint16_t b = 0; b < 4; b++)
      for (uint16_t c = 0; c < 4; c++) {
        uint16_t high = a > b ? a : b, low = a > b ? b : a;
        if (middleOf(a, b, c) != (c > high ? high : c < low ? low : c)) return false;
      }
  return true;
}
static_assert(middleWorks());

constexpr bool gives(const char *s, int32_t lat, int32_t lon) {
  Position p{};
  return parseRmc(s, p) && p.lat == lat && p.lon == lon;
}
constexpr bool rejects(const char *s) {
  Position p{7, 7};
  return !parseRmc(s, p) && p.lat == 7 && p.lon == 7;
}
static_assert(gives("$GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,,*11", 48117300, 11516666));
static_assert(gives("$GPRMC,101010,A,0854.75000,N,07637.91000,E,022.4,084.4,230394,,*19", 8912500, 76631833));
static_assert(gives("$GNRMC,101010,A,3351.5000,S,07030.0000,W,022.4,084.4,230394,,*0B", -33858333, -70500000));
static_assert(rejects("$GPRMC,101010,V,,,,,,,230394,,*3F"));
static_assert(rejects("$GPRMC,101010,A,0855.75000,N,07637.91000,E,022.4,084.4,230394,,*19"));
static_assert(rejects("$GPGGA,101010,A,0854.75000,N,07637.91000,E,022.4,084.4,230394,,*04"));
static_assert(rejects("$GPRMC,101010,A,9954.75000,N,07637.91000,E,022.4,084.4,230394,,*11"));
static_assert(rejects("$GPRMC,101010,A,0854.75"));
static_assert(rejects(""));
