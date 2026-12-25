// src/nissan_crc.* and the 0x5BC / 0x5C0 pack/unpack helpers.
#include "check.h"
#include "nissan_crc.h"
#include "leaf_5bc.h"
#include "leaf_5c0.h"

static void test_crc8() {
  // Known value: CRC of a single 0x01 byte is the polynomial itself.
  BridgeFrame f = frame(0x1DB, {0, 0, 0, 0, 0, 0, 0x01, 0});
  calc_crc8(f);
  CHECK(f.data[7] == 0x85);

  // Every table entry (leading zeroes leave the CRC at 0).
  for (int x = 0; x < 256; x++) {
    f = frame(0x1DB, {0, 0, 0, 0, 0, 0, (uint8_t)x, 0xAA});
    calc_crc8(f);
    CHECK(f.data[7] == ref_crc8(f.data));
  }
  // Chaining across all seven bytes; data[0..6] stay untouched.
  uint32_t r = 1;
  for (int n = 0; n < 1000; n++) {
    f = frame(0x55B, {0, 0, 0, 0, 0, 0, 0, 0});
    for (int i = 0; i < 8; i++) { r = r * 1103515245u + 12345u; f.data[i] = r >> 16; }
    BridgeFrame before = f;
    calc_crc8(f);
    CHECK(f.data[7] == ref_crc8(before.data));
    CHECK(memcmp(f.data, before.data, 7) == 0);
  }
}

static void test_nibble_sums() {
  // Nibbles of 12 34 56 78 9A BC DE sum to 1+2+...+14 = 105.
  BridgeFrame f = frame(0x1F2, {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0});
  calc_sum2(f);
  CHECK(f.data[7] == (0xF0 | ((105 + 2) & 0x0F)));
  calc_checksum4(f);
  CHECK(f.data[7] == (0xF0 | ((105 - 4) & 0x0F)));

  f = frame(0x390, {0, 0, 0, 0, 0, 0, 0, 0x30});
  calc_checksum4(f);
  CHECK(f.data[7] == 0x3C);  // -4 wraps to 0xC, high nibble kept
}

static void test_5bc() {
  //            CAPR   FULLCAP SEG AVET SOH SW RLIM BAL RCHGTCON RCHGTIM
  Leaf5BC s = {0x2AB, 0x155,  9,  65,  99, 1, 5,   1,  0b10110, 0x1234};
  uint8_t d[8] = {0};
  leaf5bc_pack(s, d);
  const uint8_t want[8] = {0xAA, 0xD5, 0x59, 65, 0xC7, 0xA6, 0xD2, 0x34};
  CHECK(memcmp(d, want, 8) == 0);
  CHECK(leaf5bc_unpack_capr(d) == 0x2AB);

  for (int capr = 0; capr < 1024; capr++) {
    s.LB_CAPR = capr;
    leaf5bc_pack(s, d);
    CHECK(leaf5bc_unpack_capr(d) == capr);
  }
}

static void test_5c0() {
  //           SW TIMS WUP TEMP CUR  DEG CELL DTC
  Leaf5C0 s = {2, 5,   66, 64,  0x7E, 2, 0x28, 0x99};
  uint8_t d[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x5A, 0xFF};
  leaf5c0_pack(s, d);
  const uint8_t want[8] = {0x85, 132, 128, 0x7E, 4, 0xA0, 0x5A, 0x99};  // d[6] preserved
  CHECK(memcmp(d, want, 8) == 0);
}

int main() {
  test_crc8();
  test_nibble_sums();
  test_5bc();
  test_5c0();
  return report("test_codec");
}
