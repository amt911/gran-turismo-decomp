// Structured rewrites of functions from 08B3E45C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3E45C {

using namespace gt::game::structured;

namespace {

// With two NaN operands the first argument's payload wins, whatever order the host compiler picks: keep the argument order.
static float mul_r304(float a, float b) { return std::isnan(a) ? a + a : psp_mul(a, b); }
static float add_r304(float a, float b) { return std::isnan(a) ? a + a : a + b; }

} // namespace

// (a0 = object, a1 = byte address, a2 / a3 / t0 = values): 0x08B79794(0, 0), 0x08B7BBF4(first), 0x08B79794(0, object+0x10),
// 0x08B7BC8C(byte address, a2, a3, t0), 0x08B79794(0, second) and 0x08B35254(second); clears the byte at the address when
// 0x08B7BC8C gave zero. Returns what 0x08B35254 leaves.
void func_08B61010(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), byte_address = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2), arg3 = argument(ctx, 3), arg4 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}});
    const u32 first = call(rt, ctx, 0x08B79794u, {0u, 0u});
    const u32 second = call(rt, ctx, 0x08B7BBF4u, {first});
    call(rt, ctx, 0x08B79794u, {0u, word(rt, object + 0x10u)});
    const u32 result = call(rt, ctx, 0x08B7BC8Cu, {byte_address, arg2, arg3, arg4});
    call(rt, ctx, 0x08B79794u, {0u, second});
    call(rt, ctx, guest::free, {second});
    if (result == 0u) put8(rt, byte_address, 0u);
}

} // namespace st_08B3E45C
} // namespace gt::game

GT_DECOMP(0x08B61010u, gt::game::st_08B3E45C::func_08B61010, gt::ReturnKind::Word);
