// Minimal test helpers. Expected checksums are computed here from the
// definitions (CRC-8 poly 0x85, nibble sums), not by calling src/nissan_crc.
#pragma once
#include <stdio.h>
#include <string.h>
#include <initializer_list>
#include "can_frame.h"

static int failures = 0;

#define CHECK(cond)                                                      \
  do {                                                                   \
    if (!(cond)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
                   failures++; }                                         \
  } while (0)

static inline int report(const char *name) {
  if (failures) printf("%s: %d check(s) FAILED\n", name, failures);
  else          printf("%s: ok\n", name);
  return failures ? 1 : 0;
}

// Bitwise CRC-8, polynomial 0x85, init 0, MSB first, over data[0..6].
static inline uint8_t ref_crc8(const uint8_t *d) {
  uint8_t crc = 0;
  for (int i = 0; i < 7; i++) {
    crc ^= d[i];
    for (int b = 0; b < 8; b++)
      crc = (uint8_t)((crc & 0x80) ? (crc << 1) ^ 0x85 : (crc << 1));
  }
  return crc;
}

static inline unsigned ref_nibble_sum(const uint8_t *d) {
  unsigned s = 0;
  for (int i = 0; i < 7; i++) s += (d[i] >> 4) + (d[i] & 0x0F);
  return s;
}

static inline BridgeFrame frame(uint32_t id, std::initializer_list<uint8_t> bytes) {
  BridgeFrame f = {id, false, (uint8_t)bytes.size(), {0}};
  int i = 0;
  for (uint8_t b : bytes) f.data[i++] = b;
  return f;
}

static inline bool same(const BridgeFrame &a, const BridgeFrame &b) {
  return a.id == b.id && a.ext == b.ext && a.dlc == b.dlc &&
         memcmp(a.data, b.data, 8) == 0;
}
