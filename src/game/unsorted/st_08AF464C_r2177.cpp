// Structured rewrites of functions from 08AF464C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF464C_r2177 {

using namespace gt::game::structured;

// Initialises the object (a0): vtable 0x08CD72C0 at +0, constants at +4..+0x10, three calls (0x08AF42FC with
// f12=0, f13=1, f14=0; 0x08AF430C with f12=f13=f14=0; 0x08AF431C with f12=30, f13=10, f14=0), then constants at
// +0x38..+0x4C. v0 is left as the last call (0x08AF431C) returns it.
void func_08AF464C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const float one = 1.0f;
    put_float(rt, self + 4u, 60.0f);
    put_float(rt, self + 8u, float_of(0x3DCCCCCDu));
    put_float(rt, self + 0xCu, 5000.0f);
    put_float(rt, self + 0x10u, float_of(0x3FE38E39u));
    put(rt, self, 0x08CD72C0u);  // stored in the delay slot of the first jal
    give(ctx, 0x08CD72C0u);      // the three callees hand v0 back untouched
    call(rt, ctx, 0x08AF42FCu, {self}, {0.0f, one, 0.0f});
    call(rt, ctx, 0x08AF430Cu, {self}, {0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08AF431Cu, {self}, {30.0f, 10.0f, 0.0f});
    put_float(rt, self + 0x4Cu, 5500.0f);
    put_float(rt, self + 0x38u, 10.0f);
    put_float(rt, self + 0x3Cu, 8.0f);
    put_float(rt, self + 0x40u, float_of(0x3A83126Fu));
    put_float(rt, self + 0x44u, float_of(0x3D0F5C29u));
    put_float(rt, self + 0x48u, 1.0f);
}

// Initialises the object (a0) like 0x08AF464C: vtable 0x08CD72C0 at +0, constants at +4..+0x10, the same three calls
// (0x08AF42FC, 0x08AF430C, 0x08AF431C), then constants at +0x38..+0x4C. v0 is left as the last call returns it.
void func_08AF474C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const float one = 1.0f;
    put_float(rt, self + 4u, 60.0f);
    put_float(rt, self + 8u, float_of(0x3DCCCCCDu));
    put_float(rt, self + 0xCu, 5000.0f);
    put_float(rt, self + 0x10u, float_of(0x3FE38E39u));
    put(rt, self, 0x08CD72C0u);  // stored in the delay slot of the first jal
    give(ctx, 0x08CD72C0u);      // the three callees hand v0 back untouched
    call(rt, ctx, 0x08AF42FCu, {self}, {0.0f, one, 0.0f});
    call(rt, ctx, 0x08AF430Cu, {self}, {0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08AF431Cu, {self}, {30.0f, 10.0f, 0.0f});
    put_float(rt, self + 0x4Cu, 5500.0f);
    put_float(rt, self + 0x38u, 10.0f);
    put_float(rt, self + 0x3Cu, 8.0f);
    put_float(rt, self + 0x40u, float_of(0x3A83126Fu));
    put_float(rt, self + 0x44u, float_of(0x3D0F5C29u));
    put_float(rt, self + 0x48u, 1.0f);
}

} // namespace st_08AF464C_r2177
} // namespace gt::game

GT_DECOMP(0x08AF464Cu, gt::game::st_08AF464C_r2177::func_08AF464C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF474Cu, gt::game::st_08AF464C_r2177::func_08AF474C, gt::ReturnKind::Word);
