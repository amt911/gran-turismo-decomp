// Structured rewrites of functions from 08A9DFEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A9DFEC {

using namespace gt::game::structured;

// Destroys the object at a0: installs vtable 0x08CD48C0, calls 0x08A9DCB0(1), releases the members at +0x78, +0x74, +0x4C,
// the allocator blocks at +0x48 and +0x44 (skipping sentinel 0x08D74FD0; 0x08B8542C takes a pointer into the stack), the
// handles at +0x40/+0x3C/+0x38/+0x34, +0x2C, +0x24, the pair at +0xC, then 0x08A5BB5C(this).
void func_08A9DFEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    put(rt, self, 0x08CD48C0u);
    call(rt, ctx, 0x08A9DCB0u, {1u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x78u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x74u});
    call(rt, ctx, 0x08B28DC4u, {self + 0x4Cu});
    const u32 first = word(rt, self + 0x48u);
    if (first - 0xCu != 0x08D74FD0u) {
        call(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu});
        if (signed_of(given(ctx)) <= 0)
            call(rt, ctx, 0x08B8542Cu, {first - 0xCu, frame.at(1u)});
    }
    const u32 second = word(rt, self + 0x44u);
    if (second - 0xCu != 0x08D74FD0u) {
        call(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu});
        if (signed_of(given(ctx)) <= 0)
            call(rt, ctx, 0x08B8542Cu, {second - 0xCu, frame.at(0u)});
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x40u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x3Cu});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x38u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x34u});
    call(rt, ctx, 0x08C2F9F0u, {self + 0x2Cu});
    call(rt, ctx, 0x08C2F9A4u, {self + 0x24u});
    call(rt, ctx, 0x08C301B0u, {self + 0x0Cu, word(rt, self + 0x14u)});
    call(rt, ctx, 0x08A5BB5Cu, {self});
}

} // namespace st_08A9DFEC
} // namespace gt::game

GT_DECOMP(0x08A9DFECu, gt::game::st_08A9DFEC::func_08A9DFEC, gt::ReturnKind::Word);
