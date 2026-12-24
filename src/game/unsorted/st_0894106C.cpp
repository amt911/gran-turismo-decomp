// Structured rewrites of functions from 0894106C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894106C {

using namespace gt::game::structured;

// Scales the float at +0x4A8 of the 0x268-byte slots of the object (a0): slots 0-2 for mode (a1) 0, 3-5 for mode 1, else all
// six; zero floats are left alone. Byte +0x13E2 then says whether the floats at +0x4B0 and +0xBE8 differ.
void func_08942548(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    s32 first = 0;
    s32 end = 3;
    if (mode == 1u) {
        first = 3;
        end = 6;
    } else if (mode != 0u) {
        end = 6;
    }
    u32 slot = object + static_cast<u32>(first) * 0x268u + 0x4A0u;
    for (s32 index = first; index != end; ++index, slot += 0x268u) {
        const float stored = float_at(rt, slot + 8u);
        if (stored == 0.0f) continue;
        const u32 pair = static_cast<u32>(index / 3);
        const float half = float_at(rt, object + 0x13D0u + pair * 4u) * 0.5f;
        const float input = half + float_at(rt, object + 0x3A4u + pair * 116u);
        const float mixed = call_float(rt, ctx, 0x08946C58u, {object, pair * 2u}, {input});
        const float before = float_at(rt, slot + 8u);
        const float factor = call_float(rt, ctx, 0x089467ACu, {slot + 0x22Cu}, {mixed});
        put_float(rt, slot + 8u, before * factor);
    }
    const bool equal = float_at(rt, object + 0x4B0u) == float_at(rt, object + 0xBE8u);
    put8(rt, object + 0x13E2u, 0u);
    if (!equal) put8(rt, object + 0x13E2u, 1u);
    give(ctx, 1u);  // `addiu v0, zero, 1` in the delay slot of the equal branch; skipped when equal
}

} // namespace st_0894106C
} // namespace gt::game

GT_DECOMP(0x08942548u, gt::game::st_0894106C::func_08942548, gt::ReturnKind::Word);
