// Structured rewrites of functions from 08ACF390 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACF390 {

using namespace gt::game::structured;

// Refresh handler for the object at a0: notifies the +0xFC tracker, swaps the global token at 0x08D00414, samples the timer at
// +0xB8 into +0xF0/+0xF4, flips the flag at +0xF8, asks the vtable slot +8 whether to tear down, and reports the timer in seconds.
void func_08ACF390(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 tracker = object + 0xFCu;
    const u32 timer = object + 0xB8u;
    const u32 slot = 0x08D00414u;
    u32 token;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved callers(rt, ctx, frame, {{31u, 0x14u}});
        call(rt, ctx, 0x08AF4F24u, {tracker, word(rt, object + 0xF8u)});
        token = call(rt, ctx, 0x08C7AA88u);
        call(rt, ctx, 0x08C7AA50u, {0u, 0x10u});
        const u32 old = word(rt, slot);
        const u32 swapped = call(rt, ctx, 0x08B59A24u, {word(rt, object + 0x18u), old, 1u});
        put(rt, slot, swapped);
        call(rt, ctx, 0x08B1B1E4u, {timer});
        const GuestResult pair = call_full(rt, ctx, 0x08B1B198u, {timer});
        put(rt, object + 0xF0u, pair.v0);
        put(rt, object + 0xF4u, pair.v1);
        const u32 flag = word(rt, object + 0xF8u) ^ 1u;
        put(rt, object + 0xF8u, flag);
        call(rt, ctx, 0x08AF4F90u, {tracker, flag});
        if (call_virtual(rt, ctx, object, 8u, {object}) != 0u) call(rt, ctx, 0x08B58E84u, {0u});
        call(rt, ctx, 0x08B2E314u, {6u, 0u});
        call(rt, ctx, 0x08B2E0A4u, {given(ctx)});
        const float micro = float_of(0x358637BDu);
        const float scale = static_cast<float>(s32_at(rt, object + 0xF0u));
        call_float(rt, ctx, 0x08AB978Cu, {}, {psp_mul(scale, micro)});
    }
    tail_call(ctx, 0x08C7AA50u, {0u, token}, {});
}

} // namespace st_08ACF390
} // namespace gt::game

GT_DECOMP(0x08ACF390u, gt::game::st_08ACF390::func_08ACF390, gt::ReturnKind::Word);
