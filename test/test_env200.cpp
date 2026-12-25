// Behaviour of src/env200_translation.cpp (file-static state: steps run in order).
#include "check.h"
#include "can_bus_stub.h"
#include "env200_translation.h"

static bool translate(BridgeFrame &f, BridgeBus from = BUS_B) {
  sent.clear();
  return env200_translate(from, f);
}

int main() {
  BridgeFrame f = frame(0x123, {1, 2, 3, 4, 5, 6, 7, 8});
  const BridgeFrame before = f;
  CHECK(translate(f));
  CHECK(same(f, before));
  CHECK(sent.empty());

  // 0x55B (SOC 50 %) is forwarded unchanged and answers toward its own bus.
  f = frame(0x55B, {125, 0, 0, 0, 0, 0, 0, 0x11});
  const BridgeFrame soc = f;
  CHECK(translate(f, BUS_B));
  CHECK(same(f, soc));
  CHECK(sent.size() == 2 && sent[0].frame.id == 0x5E3 && sent[1].frame.id == 0x5C5);
  CHECK(sent.size() == 2 && sent[0].bus == BUS_B && sent[1].bus == BUS_B);

  // 0x355 every 4th 0x1F2.
  f = frame(0x1F2, {0, 0, 0, 0, 0, 0, 0, 0});
  for (int i = 0; i < 3; i++) { CHECK(translate(f)); CHECK(sent.empty()); }
  CHECK(translate(f));
  CHECK(sent.size() == 1 && sent[0].frame.id == 0x355 && sent[0].bus == BUS_B);

  // 0x5BC: GIDs (300) kept, other bits of data[1] and data[5] cleared.
  f = frame(0x5BC, {75, 0x3F, 0, 0, 0, 0xEF, 0, 0});
  CHECK(translate(f));
  CHECK(f.data[0] == 75 && f.data[1] == 0x00 && f.data[5] == 0x03);
  // With the mux bit set, the last GID value is reused.
  f = frame(0x5BC, {0xFF, 0xC0, 0, 0, 0, 0x10, 0, 0});
  CHECK(translate(f));
  CHECK(f.data[0] == 75 && f.data[1] == 0x00);

  // 0x59E: QC capacity 230 * 50 % = 115, CRC redone.
  f = frame(0x59E, {0, 0, 0, 0xF0, 0x05, 0, 0, 0});
  CHECK(translate(f));
  CHECK(f.data[3] == 0xF3 && f.data[4] == 0x9D);
  CHECK(f.data[7] == ref_crc8(f.data));

  f = frame(0x679, {0});
  CHECK(translate(f));
  CHECK(sent.size() == 2 && sent[0].frame.id == 0x603 && sent[1].frame.id == 0x605);

  return report("test_env200");
}
