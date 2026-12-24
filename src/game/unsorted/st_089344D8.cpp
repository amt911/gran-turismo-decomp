// Structured rewrites of functions from 089344D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089344D8 {

using namespace gt::game::structured;

// Resolves the record in a0 through 0x089363FC / 0x08936584 / 0x089368DC and compares its words with the resolved copy.
// Answers 0 when the key is all-ones, the lookup fails or a later field differs, 1 when the pair at +0x18 / +0x1C differs,
// else 1 when byte +0x15E is nonzero.
void func_089344D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x100u);

    const u32 reader = call(rt, ctx, 0x089363FCu, {record});
    call(rt, ctx, 0x08936584u, {reader, 0u, word(rt, record), word(rt, record + 4u), frame.at(0u)});
    const u32 key_lo = word(rt, frame.at(0u));
    const u32 key_hi = word(rt, frame.at(4u));
    if (key_lo == 0xFFFFFFFFu && key_hi == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 lookup_reader = call(rt, ctx, 0x089363FCu, {});
    if (call(rt, ctx, 0x089368DCu, {lookup_reader, 0u, key_lo, key_hi}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 copy_reader = call(rt, ctx, 0x089363FCu, {});
    call(rt, ctx, 0x08936584u, {copy_reader, 0u, word(rt, frame.at(0u)), word(rt, frame.at(4u)), frame.at(0x20u)});

    if (word(rt, record + 0x18u) != word(rt, frame.at(0x20u)) || word(rt, record + 0x1Cu) != word(rt, frame.at(0x24u))) {
        give(ctx, 1u);
        return;
    }
    static const u32 kPairs[][2] = {
        {0x20u, 0x28u},   {0x24u, 0x2Cu},   {0x28u, 0x48u},   {0x2Cu, 0x4Cu},   {0x30u, 0x78u},   {0x34u, 0x7Cu},
        {0x38u, 0x68u},   {0x3Cu, 0x6Cu},   {0x40u, 0x70u},   {0x44u, 0x74u},   {0x48u, 0x30u},   {0x4Cu, 0x34u},
        {0x50u, 0xD8u},   {0x54u, 0xDCu},   {0x68u, 0x60u},   {0x6Cu, 0x64u},   {0x70u, 0x58u},   {0x74u, 0x5Cu},
        {0x78u, 0x50u},   {0x7Cu, 0x54u},   {0x80u, 0x90u},   {0x84u, 0x94u},   {0x88u, 0x98u},   {0x8Cu, 0x9Cu},
        {0x90u, 0xA0u},   {0x94u, 0xA4u},   {0x98u, 0xA8u},   {0x9Cu, 0xACu},   {0xA0u, 0x80u},   {0xA4u, 0x84u},
        {0xA8u, 0x88u},   {0xACu, 0x8Cu},   {0xB0u, 0xC8u},   {0xB4u, 0xCCu},   {0xB8u, 0xC0u},   {0xBCu, 0xC4u},
        {0xC0u, 0xD0u},   {0xC4u, 0xD4u},   {0xC8u, 0xB8u},   {0xCCu, 0xBCu},   {0xD0u, 0xB0u},   {0xD4u, 0xB4u},
        {0xD8u, 0x38u},   {0xDCu, 0x3Cu},   {0xE0u, 0x40u},   {0xE4u, 0x44u},
    };
    for (const auto &pair : kPairs) {
        if (word(rt, record + pair[0]) != word(rt, frame.at(pair[1]))) {
            give(ctx, 1u);
            return;
        }
    }
    u32 previous = word(rt, record + 0xF0u);
    if (previous != 0xFFFFFFFFu) {
        give(ctx, 1u);
        return;
    }
    for (const u32 offset : {0xF4u, 0xF8u, 0xFCu, 0x100u, 0x104u}) {
        const u32 value = word(rt, record + offset);
        if (value != previous) {
            give(ctx, 1u);
            return;
        }
        previous = value;
    }
    give(ctx, u8_at(rt, record + 0x15Eu) != 0u ? 1u : 0u);
}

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

// (object, index): float at the record (word(object+0xC)) for half-index index>>1: -f(+0x10) - (f(+0x318) - f(+0x330)) + f(+0xC).
void func_0893C91C(Runtime &rt, AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(argument(ctx, 1)) >> 1;
    const u32 base = word(rt, argument(ctx, 0) + 0xCu);
    const u32 scaled = static_cast<u32>(index) * 4u;
    const u32 row = base + scaled;
    const u32 offset = static_cast<u32>(index) * 0x74u + 0x360u;
    const u32 record = base + offset;
    give(ctx, offset);
    const float first = -float_at(rt, record + 0x10u);
    const float second = float_at(rt, row + 0x318u) - float_at(rt, row + 0x330u);
    give_float(ctx, (first - second) + float_at(rt, record + 0xCu));
}

} // namespace st_089344D8
} // namespace gt::game

GT_DECOMP(0x089344D8u, gt::game::st_089344D8::func_089344D8, gt::ReturnKind::Word);
GT_DECOMP(0x0893B6ECu, gt::game::st_089344D8::func_0893B6EC, gt::ReturnKind::Word);
GT_DECOMP(0x0893C2C0u, gt::game::st_089344D8::func_0893C2C0, gt::ReturnKind::Word);
GT_DECOMP(0x0893C91Cu, gt::game::st_089344D8::func_0893C91C, gt::ReturnKind::Float);
