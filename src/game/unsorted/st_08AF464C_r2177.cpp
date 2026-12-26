// Structured rewrites of functions from 08AF464C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the object (a0): vtable 0x08CD72C0 at +0, constants at +4..+0x10, three calls (0x08AF42FC with
// f12=0, f13=1, f14=0; 0x08AF430C with f12=f13=f14=0; 0x08AF431C with f12=30, f13=10, f14=0), then constants at
// +0x38..+0x4C. v0 is left as the last call (0x08AF431C) returns it.
GT_FUNCTION(0x08AF464Cu, func_08AF464C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const float one = 1.0f;
    put_float(game, self + 4u, 60.0f);
    put_float(game, self + 8u, float_of(0x3DCCCCCDu));
    put_float(game, self + 0xCu, 5000.0f);
    put_float(game, self + 0x10u, float_of(0x3FE38E39u));
    put(game, self, 0x08CD72C0u);  // stored in the delay slot of the first jal
          // the three callees hand v0 back untouched
    func_08AF42FC(game, self, 0.0f, one, 0.0f);
    func_08AF430C(game, self, 0.0f, 0.0f, 0.0f);
    func_08AF431C(game, self, 30.0f, 10.0f, 0.0f);
    put_float(game, self + 0x4Cu, 5500.0f);
    put_float(game, self + 0x38u, 10.0f);
    put_float(game, self + 0x3Cu, 8.0f);
    put_float(game, self + 0x40u, float_of(0x3A83126Fu));
    put_float(game, self + 0x44u, float_of(0x3D0F5C29u));
    put_float(game, self + 0x48u, 1.0f);
}

// Initialises the object (a0) like 0x08AF464C: vtable 0x08CD72C0 at +0, constants at +4..+0x10, the same three calls
// (0x08AF42FC, 0x08AF430C, 0x08AF431C), then constants at +0x38..+0x4C. v0 is left as the last call returns it.
GT_FUNCTION(0x08AF474Cu, func_08AF474C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const float one = 1.0f;
    put_float(game, self + 4u, 60.0f);
    put_float(game, self + 8u, float_of(0x3DCCCCCDu));
    put_float(game, self + 0xCu, 5000.0f);
    put_float(game, self + 0x10u, float_of(0x3FE38E39u));
    put(game, self, 0x08CD72C0u);  // stored in the delay slot of the first jal
          // the three callees hand v0 back untouched
    func_08AF42FC(game, self, 0.0f, one, 0.0f);
    func_08AF430C(game, self, 0.0f, 0.0f, 0.0f);
    func_08AF431C(game, self, 30.0f, 10.0f, 0.0f);
    put_float(game, self + 0x4Cu, 5500.0f);
    put_float(game, self + 0x38u, 10.0f);
    put_float(game, self + 0x3Cu, 8.0f);
    put_float(game, self + 0x40u, float_of(0x3A83126Fu));
    put_float(game, self + 0x44u, float_of(0x3D0F5C29u));
    put_float(game, self + 0x48u, 1.0f);
}

} // namespace gt::game
