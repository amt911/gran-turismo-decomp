// Structured rewrites of functions from 08AF464C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the object (a0): vtable 0x08CD72C0 at +0, constants at +4..+0x10, three calls (0x08AF42FC with
// f12=0, f13=1, f14=0; 0x08AF430C with f12=f13=f14=0; 0x08AF431C with f12=30, f13=10, f14=0), then constants at
// +0x38..+0x4C. v0 is left as the last call (0x08AF431C) returns it.
GT_FUNCTION(0x08AF464Cu, Class_08CD72C0_construct, Void, (Game &game, Ptr<Object_08872548_1> self)) {
    GT_FRAME(0x10u);
    const float one = 1.0f;
    self->f4 = 60.0f;
    self->f8 = float_of(0x3DCCCCCDu);
    self->fC = 5000.0f;
    self->f10 = float_of(0x3FE38E39u);
    self->method_table = pointer_cast<Object_08872548_table>(methods_08CD72C0);  // stored in the delay slot of the first jal
          // the three callees hand v0 back untouched
    func_08AF42FC(game, self, 0.0f, one, 0.0f);
    func_08AF430C(game, self, 0.0f, 0.0f, 0.0f);
    func_08AF431C(game, self, 30.0f, 10.0f, 0.0f);
    self->f4C = 5500.0f;
    self->distance = 10.0f;
    self->depth = 8.0f;
    self->f40 = float_of(0x3A83126Fu);
    self->f44 = float_of(0x3D0F5C29u);
    self->f48 = 1.0f;
}

// Initialises the object (a0) like 0x08AF464C: vtable 0x08CD72C0 at +0, constants at +4..+0x10, the same three calls
// (0x08AF42FC, 0x08AF430C, 0x08AF431C), then constants at +0x38..+0x4C. v0 is left as the last call returns it.
GT_FUNCTION(0x08AF474Cu, Class_08CD72C0_construct_2, Void, (Game &game, Ptr<Object_08872548_1> self)) {
    GT_FRAME(0x10u);
    const float one = 1.0f;
    self->f4 = 60.0f;
    self->f8 = float_of(0x3DCCCCCDu);
    self->fC = 5000.0f;
    self->f10 = float_of(0x3FE38E39u);
    self->method_table = pointer_cast<Object_08872548_table>(methods_08CD72C0);  // stored in the delay slot of the first jal
          // the three callees hand v0 back untouched
    func_08AF42FC(game, self, 0.0f, one, 0.0f);
    func_08AF430C(game, self, 0.0f, 0.0f, 0.0f);
    func_08AF431C(game, self, 30.0f, 10.0f, 0.0f);
    self->f4C = 5500.0f;
    self->distance = 10.0f;
    self->depth = 8.0f;
    self->f40 = float_of(0x3A83126Fu);
    self->f44 = float_of(0x3D0F5C29u);
    self->f48 = 1.0f;
}

} // namespace gt::game
