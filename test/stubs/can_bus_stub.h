// Records what the translation layers inject through canbus_send().
// Include from exactly one .cpp per test binary.
#pragma once
#include <vector>
#include "can_bus.h"

struct Sent { BridgeBus bus; BridgeFrame frame; };
static std::vector<Sent> sent;

void canbus_send(BridgeBus bus, const BridgeFrame &in) { sent.push_back({bus, in}); }
