// Behaviour of src/leaf_translation.cpp. The translation keeps file-static
// state, so these steps run in order: AZE0 (boot default) first, then ZE0.
#include "check.h"
#include "can_bus_stub.h"
#include "leaf_translation.h"

static bool translate(BridgeFrame &f, BridgeBus from = BUS_B) {
  sent.clear();
  return leaf_translate(from, f);
}

static const Sent *find_sent(uint32_t id) {
  for (const Sent &s : sent)
    if (s.frame.id == id) return &s;
  return nullptr;
}

static void test_passthrough_and_blocking() {
  BridgeFrame f = frame(0x123, {1, 2, 3, 4, 5, 6, 7, 8});
  const BridgeFrame before = f;
  CHECK(translate(f));
  CHECK(same(f, before));
  CHECK(sent.empty());

  for (uint32_t id : {0x633, 0x625, 0x355, 0x5EC, 0x5C5, 0x3B8}) {
    f = frame(id, {0, 0, 0, 0, 0, 0, 0, 0});
    CHECK(!translate(f));
  }
}

static void test_aze0() {
  // SOC 50.0 % (raw 500) is captured; ALU answer is written; CRC redone.
  BridgeFrame f = frame(0x55B, {125, 0x00, 0x00, 0, 0, 0, 0, 0});
  CHECK(translate(f));
  CHECK(f.data[2] == 0x55);
  CHECK(f.data[7] == ref_crc8(f.data));

  // Dash SOC rescaled from the 5..95 % window: 50 % stays 50.
  f = frame(0x1DB, {0, 0, 0, 0, 0, 0, 0, 0});
  CHECK(translate(f, BUS_B));
  CHECK(f.data[4] == 50);
  CHECK(f.data[7] == ref_crc8(f.data));

  // Injected frames go to the bus 0x1DB came from: 0x355 every 2nd 0x284.
  f = frame(0x284, {0, 0, 0, 0, 0, 0, 0, 0});
  CHECK(translate(f, BUS_A));
  CHECK(sent.empty());
  CHECK(translate(f, BUS_A));
  CHECK(sent.size() == 1 && sent[0].frame.id == 0x355 && sent[0].bus == BUS_B);

  // QC capacity: 230 * 50 % = 115.
  f = frame(0x59E, {0, 0, 0, 0, 0x05, 0, 0, 0});
  CHECK(translate(f));
  CHECK(f.data[2] == 0x0E && f.data[3] == 0x63 && f.data[4] == 0x9D);
  CHECK(f.data[7] == ref_crc8(f.data));

  // 80 % charge limit: above 80 % on slow charge, 0x1DB asks to stop.
  f = frame(0x1F2, {0x80, 0, 0x20, 0, 0, 0, 0, 0});
  const BridgeFrame before = f;
  CHECK(translate(f));
  CHECK(same(f, before));  // AZE0 leaves 0x1F2 alone
  f = frame(0x55B, {225, 0, 0, 0, 0, 0, 0, 0});  // 90 %
  translate(f);
  f = frame(0x1DB, {0, 0, 0, 0, 0, 0, 0, 0});
  translate(f);
  CHECK((f.data[1] & 0x1F) == 2);
  CHECK(f.data[3] & 0x10);
  CHECK(f.data[7] == ref_crc8(f.data));
}

static void test_ze0() {
  // A 6-byte 0x50A identifies ZE0 and is widened to the AZE0 layout.
  BridgeFrame f = frame(0x50A, {0, 0, 0, 0, 0, 0});
  CHECK(translate(f));
  CHECK(f.dlc == 8 && f.data[6] == 0x04 && f.data[7] == 0x00);
  bool confirmed = false;
  CHECK(strncmp(leaf_detected_vehicle(&confirmed), "ZE0", 3) == 0);
  CHECK(confirmed);

  f = frame(0x59E, {0, 0, 0, 0, 0, 0, 0, 0});
  CHECK(!translate(f));  // blocked on ZE0

  // VCM waking (0x50B) makes 0x1DB carry the relay bits.
  f = frame(0x50B, {0, 0, 0, 0xC0, 0, 0, 0});
  CHECK(translate(f));
  CHECK(f.dlc == 7);
  f = frame(0x1DB, {0, 0, 0, 0, 0, 0, 0, 0});
  CHECK(translate(f));
  CHECK((f.data[3] & 0x28) == 0x28);
  CHECK(f.data[7] == ref_crc8(f.data));

  f = frame(0x55B, {125, 0, 0, 0, 0, 0, 0, 0});
  CHECK(translate(f));
  CHECK((f.data[6] & 0x30) == 0x20);
  CHECK(f.data[7] == ref_crc8(f.data));

  // Generated PDM frames carry a valid nibble checksum.
  f = frame(0x50C, {0, 0, 0, 0, 0, 0});
  CHECK(translate(f));
  for (uint32_t id : {0x625, 0x5C5, 0x3B8, 0x390, 0x393}) CHECK(find_sent(id));
  for (uint32_t id : {0x390, 0x393}) {
    const Sent *s = find_sent(id);
    if (s) CHECK((s->frame.data[7] & 0x0F) == ((ref_nibble_sum(s->frame.data) - 4) & 0x0F));
  }

  // With a 40 kWh pack detected, 0x1F2 is rewritten and re-checksummed.
  f = frame(0x5EB, {0, 0, 0, 0, 0, 0, 0, 0});
  translate(f);
  f = frame(0x1F2, {0, 0, 0x20, 0, 0, 0, 0, 0x50});
  CHECK(translate(f));
  CHECK(f.data[3] == 0xA0);
  CHECK((f.data[7] & 0xF0) == 0x50);
  CHECK((f.data[7] & 0x0F) == ((ref_nibble_sum(f.data) + 2) & 0x0F));
}

int main() {
  test_passthrough_and_blocking();
  test_aze0();
  test_ze0();
  return report("test_leaf");
}
