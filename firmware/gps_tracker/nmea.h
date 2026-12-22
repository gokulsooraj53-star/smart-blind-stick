// Reads the position from a GPS "RMC" sentence, for example:
// $GPRMC,123519,A,0854.7500,N,07637.9100,E,...*hh   (A = valid fix, V = no fix)
#pragma once
#include <stdint.h>

struct Position {
  int32_t lat;  // millionths of a degree, north positive
  int32_t lon;  // millionths of a degree, east positive
};

inline int hexDigit(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

// The two hex digits after '*' must equal the XOR of everything between '$' and '*'.
inline bool checksumOk(const char *s) {
  if (*s++ != '$') return false;
  int sum = 0;
  while (*s && *s != '*') sum ^= *s++;
  if (*s != '*') return false;
  int high = hexDigit(s[1]);
  return high >= 0 && hexDigit(s[2]) >= 0 && sum == high * 16 + hexDigit(s[2]);
}

inline const char *field(const char *s, int n) {
  while (n > 0 && *s) {
    if (*s++ == ',') n--;
  }
  return s;
}

// GPS sends degrees and minutes run together: 0854.7500 is 8 degrees, 54.75 minutes.
// Returns millionths of a degree, or -1 if the field is empty or malformed.
inline int32_t toMicroDegrees(const char *s, int32_t maxDegrees) {
  int32_t whole = 0, fraction = 0, scale = 100000;
  int digits = 0;
  for (; *s >= '0' && *s <= '9' && digits < 6; s++, digits++) whole = whole * 10 + (*s - '0');
  if (digits < 3 || *s != '.') return -1;
  for (s++; *s >= '0' && *s <= '9'; s++) {
    scale /= 10;
    fraction += (*s - '0') * scale;
  }
  int32_t degrees = whole / 100, minutes = whole % 100;
  if (*s != ',' || minutes > 59 || degrees > maxDegrees) return -1;
  return degrees * 1000000 + (minutes * 100000 + fraction) / 6;  // minutes / 60, in millionths
}

// Changes `out` and returns true only for an undamaged sentence with a valid fix.
inline bool parseRmc(const char *s, Position &out) {
  if (!checksumOk(s)) return false;
  if (s[3] != 'R' || s[4] != 'M' || s[5] != 'C' || s[6] != ',') return false;
  if (*field(s, 2) != 'A') return false;
  int32_t lat = toMicroDegrees(field(s, 3), 90);
  int32_t lon = toMicroDegrees(field(s, 5), 180);
  char ns = *field(s, 4), ew = *field(s, 6);
  if (lat < 0 || lon < 0 || (ns != 'N' && ns != 'S') || (ew != 'E' && ew != 'W')) return false;
  out.lat = ns == 'S' ? -lat : lat;
  out.lon = ew == 'W' ? -lon : lon;
  return true;
}
