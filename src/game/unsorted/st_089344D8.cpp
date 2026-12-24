// Structured rewrites of functions from 089344D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089344D8 {

using namespace gt::game::structured;

// Raises the level kept at state + 0x740 (state = word at owner + 8): owner, mode (a1), byte stored with it (a2), input f12.
// Mode -1 does nothing (v0 = -1). Modes 0 / 1 give input / 10000, mode 2 gives |input / 50| (at least 0.2), others 0.
// The clamp keeps the level in [0, 1] (below 0.2 it becomes 0); in mode 0 the owner's first word through 0x0894D050 halves it.
void func_0893B6EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), mode = argument(ctx, 1), byte_arg = argument(ctx, 2);
    const float input = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{18u, 0x8u}, {16u, 0x0u}, {31u, 0xCu}, {17u, 0x4u}});
    put_float(rt, frame.at(0x10u), float_argument(ctx, 8u));  // the caller's f20
    const u32 state = word(rt, owner + 8u);
    if (mode == 0xFFFFFFFFu) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    give(ctx, 2u);  // the mode compared with; the call below replaces it
    float level = 0.0f;
    bool clamp = true;
    if (mode == 0u || mode == 1u) {
        level = input / float_of(0x461C4000u);
    } else if (mode == 2u) {
        level = input / float_of(0x42480000u);
        if (level < 0.0f) level = -level;
        if (level < float_of(0x3E4CCCCDu)) {
            level = float_of(0x3E4CCCCDu);
            clamp = false;
        }
    }
    if (clamp) {
        if (float_of(0x3F800000u) < level) level = float_of(0x3F800000u);
        else if (level < float_of(0x3E4CCCCDu)) level = 0.0f;
        if (mode == 0u && call(rt, ctx, 0x0894D050u, {word(rt, owner)}) != 0u)
            level = psp_mul(level, 0.5f);
    }
    if (float_at(rt, state + 0x740u) < level) {
        put8(rt, state + 0x749u, byte_arg);
        put_float(rt, state + 0x740u, level);
        put8(rt, state + 0x748u, mode);
    }
}

// (source, dest): copies the byte at source+0x110 to dest+0x140C, or when zero the halfword at dest+0x2A6 / 100; the byte at
// source+0x111 to dest+0x140D, or when zero (halfword at dest+0x23C + 900) / 100.
void func_0893C2C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 dest = argument(ctx, 1);
    const u32 flag = u8_at(rt, source + 0x110u);
    if (flag != 0u) {
        put8(rt, dest + 0x140Cu, flag);
        give(ctx, flag);
    } else {
        const u32 scaled = static_cast<u32>(high_product(u16_at(rt, dest + 0x2A6u), 0x51EB851Fu) >> 5);
        put8(rt, dest + 0x140Cu, scaled);
        give(ctx, 0x51EB851Fu);
    }
    const u32 second = u8_at(rt, source + 0x111u);
    if (second != 0u) {
        put8(rt, dest + 0x140Du, second);
    } else {
        const s32 value = static_cast<s32>(u16_at(rt, dest + 0x23Cu)) + 0x384;
        const u32 result = static_cast<u32>(high_product_signed(value, 0x10624DD3) >> 6);
        put8(rt, dest + 0x140Du, result);
        give(ctx, 0x10624DD3u);
    }
}

} // namespace st_089344D8
} // namespace gt::game

GT_DECOMP(0x0893B6ECu, gt::game::st_089344D8::func_0893B6EC, gt::ReturnKind::Word);
GT_DECOMP(0x0893C2C0u, gt::game::st_089344D8::func_0893C2C0, gt::ReturnKind::Word);
