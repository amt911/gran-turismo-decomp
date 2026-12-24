// Structured rewrites of functions from 08AF464C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF464C {

using namespace gt::game::structured;

// Initialises the object (a0): constants at +4..+0x10 and vtable 0x08CD72C0 at +0, three calls (0x08AF42FC with f12=0,
// f13=1, f14=0; 0x08AF430C with f12=f13=f14=0; 0x08AF431C with f12=30, f13=10, f14=0), then constants at +0x38..+0x4C.
// Returns the vtable pointer 0x08CD72C0 in v0 (the last call's result is overwritten by the final constants).
void func_08AF464C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, 0x42700000u);
    put(rt, self + 8u, 0x3DCCCCCDu);
    put(rt, self + 0xCu, 0x459C4000u);
    put(rt, self + 0x10u, 0x3FE38E39u);
    put(rt, self, 0x08CD72C0u);
    call(rt, ctx, 0x08AF42FCu, {self}, {0.0f, 1.0f, 0.0f});
    call(rt, ctx, 0x08AF430Cu, {self}, {0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08AF431Cu, {self}, {float_of(0x41F00000u), float_of(0x41200000u), 0.0f});
    put(rt, self + 0x4Cu, 0x45ABE000u);
    put(rt, self + 0x38u, 0x41200000u);
    put(rt, self + 0x3Cu, 0x41000000u);
    put(rt, self + 0x40u, 0x3A83126Fu);
    put(rt, self + 0x44u, 0x3D0F5C29u);
    put(rt, self + 0x48u, 0x3F800000u);
    give(ctx, 0x08CD72C0u);
}

// Initialises the object (a0) like 0x08AF464C: constants at +4..+0x10 and vtable 0x08CD72C0 at +0, the same three calls
// (0x08AF42FC, 0x08AF430C, 0x08AF431C), then constants at +0x38..+0x4C. Returns 0x08CD72C0 in v0.
void func_08AF474C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, 0x42700000u);
    put(rt, self + 8u, 0x3DCCCCCDu);
    put(rt, self + 0xCu, 0x459C4000u);
    put(rt, self + 0x10u, 0x3FE38E39u);
    put(rt, self, 0x08CD72C0u);
    call(rt, ctx, 0x08AF42FCu, {self}, {0.0f, 1.0f, 0.0f});
    call(rt, ctx, 0x08AF430Cu, {self}, {0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08AF431Cu, {self}, {float_of(0x41F00000u), float_of(0x41200000u), 0.0f});
    put(rt, self + 0x4Cu, 0x45ABE000u);
    put(rt, self + 0x38u, 0x41200000u);
    put(rt, self + 0x3Cu, 0x41000000u);
    put(rt, self + 0x40u, 0x3A83126Fu);
    put(rt, self + 0x44u, 0x3D0F5C29u);
    put(rt, self + 0x48u, 0x3F800000u);
    give(ctx, 0x08CD72C0u);
}

} // namespace st_08AF464C
} // namespace gt::game

GT_DECOMP(0x08AF464Cu, gt::game::st_08AF464C::func_08AF464C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF474Cu, gt::game::st_08AF464C::func_08AF474C, gt::ReturnKind::Word);
