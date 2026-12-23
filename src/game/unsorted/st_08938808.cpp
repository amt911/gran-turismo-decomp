// Structured rewrites of functions from 08938808 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08938808 {

using namespace gt::game::structured;

// Sets the value a2 for key a1 in the object a0: 0x08939F4C locks, 0x0893A174 looks the key up; a found index runs
// 0x0893A3DC, copies the value with 0x08B79A88 and commits with 0x0893A13C; 0x08939F54 unlocks. Returns 1 if it ran.
void func_0893A414(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08939F4Cu, {object});
    const u32 index = call(rt, ctx, 0x0893A174u, {object, key});
    u32 ran = 0u;
    if (index != 0xFFFFFFFFu) {
        ran = 1u;
        const u32 destination = call(rt, ctx, 0x0893A3DCu, {object, index});
        call(rt, ctx, 0x08B79A88u, {value, destination, word(rt, object + 4u)});
        call(rt, ctx, 0x0893A13Cu, {object, index});
    }
    call(rt, ctx, 0x08939F54u, {object});
    give(ctx, ran);
}

// Converts four byte channels arg4..arg7 (a0..a3 point at the outputs): a0 = arg4 * 0.01, a1 = arg5 * 5 * 9.8,
// a2 = arg6 * 0.01, a3 = arg7 * 5 * 9.8.
void func_089416D4(Runtime &rt, AllegrexContext &ctx) {
    const float arg4 = static_cast<float>(static_cast<s32>(argument(ctx, 4) & 0xFFu));
    const float arg5 = static_cast<float>(static_cast<s32>(argument(ctx, 5) & 0xFFu));
    const float arg6 = static_cast<float>(static_cast<s32>(argument(ctx, 6) & 0xFFu));
    const float arg7 = static_cast<float>(static_cast<s32>(argument(ctx, 7) & 0xFFu));
    put_float(rt, argument(ctx, 0), arg4 * 0.01f);
    put_float(rt, argument(ctx, 1), arg5 * 5.0f * 9.8f);
    put_float(rt, argument(ctx, 2), arg6 * 0.01f);
    put_float(rt, argument(ctx, 3), arg7 * 5.0f * 9.8f);
}

} // namespace st_08938808
} // namespace gt::game

GT_DECOMP(0x0893A414u, gt::game::st_08938808::func_0893A414, gt::ReturnKind::Word);
GT_DECOMP(0x089416D4u, gt::game::st_08938808::func_089416D4, gt::ReturnKind::Word);
