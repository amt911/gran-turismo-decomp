// Structured rewrites of functions from 08A9109C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A9109C {

using namespace gt::game::structured;

// Math.clamp(x, lo, hi): argument 0 is the result value, argument 2 the three argument values; each number is read through virtual +0x54.
void func_08AA39FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 values = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const auto number = [&](u32 offset) {
        const u32 value = word(rt, values + offset);
        if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2BB8u});
        const u32 method = word(rt, word(rt, value) + 0x54u);
        give(ctx, method);
        return call_float(rt, ctx, method, {value});
    };
    float x = number(0u);
    const float low = number(4u);
    const float high = number(8u);
    if (x < low) x = low;
    const float clamped = x < high ? x : high;

    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08A87EECu, {temporary}, {clamped});
    if (result != temporary) call(rt, ctx, 0x08A5BAD8u, {result, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

} // namespace st_08A9109C
} // namespace gt::game

GT_DECOMP(0x08AA39FCu, gt::game::st_08A9109C::func_08AA39FC, gt::ReturnKind::Void);
