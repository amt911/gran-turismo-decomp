// Structured rewrites of functions from 08917B60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08917B60 {

using namespace gt::game::structured;

// Prepares the object through 0x08917888 / 0x08917898 / 0x089178A0, asks its virtual +0x24 for a second argument, and looks the
// given argument up with 0x088DA5F4; when the result has byte +0xB set it tail-calls 0x08917AB0(object).
void func_08917B60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0u);
    const u32 given_argument = argument(ctx, 1u);
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x08917888u, {object}) != 1u) {
            if (call(rt, ctx, 0x08917898u, {object}) != 1u) {
                if (static_cast<s32>(call_virtual(rt, ctx, object, 0x24u, {object, 0u})) < 0) return;
                call(rt, ctx, 0x089178A0u, {object});
                const u32 second = call_virtual(rt, ctx, object, 0x24u, {object, 0u});
                const u32 found = call(rt, ctx, 0x088DA5F4u, {given_argument, second});
                if (found != 0u) {
                    const u32 found_flag = u8_at(rt, found + 0xBu);
                    give(ctx, found_flag);
                    tail = found_flag != 0u;
                }
            }
        }
    }
    if (tail) tail_call(ctx, 0x08917AB0u, {object});
}

// Chooses a mode (a1) and a value (a2) for the object from its kind (0x08917888/90/98), the index and the low byte of the flag,
// then tail-calls 0x08917ECC(object, mode, value).
void func_08918170(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0u);
    const u32 index = argument(ctx, 1u);
    const u32 flag = argument(ctx, 2u) & 0xFFu;
    u32 mode = 0u;
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x08917888u, {self}) != 0u) {
            if (index >= 0xFu) {
                give(ctx, 0u);
                mode = 3u;
                value = 0xFFFFFFFFu;
            } else {
                const u32 bit = 1u << index;
                if ((bit & 0x6485u) != 0u) {
                    give(ctx, bit);
                    mode = 0xBu;
                    value = 0u;
                } else if ((bit & 0xB72u) != 0u) {
                    give(ctx, bit & 0xB72u);
                    mode = 0xBu;
                    value = 1u;
                } else {
                    give(ctx, 0u);
                    mode = 3u;
                    value = 0xFFFFFFFFu;
                }
            }
        } else if (call(rt, ctx, 0x08917890u, {self}) != 0u) {
            mode = 0xCu;
            value = 0xFFFFFFFFu;
        } else if (call(rt, ctx, 0x08917898u, {self}) != 0u) {
            give(ctx, index < 0xDu ? 1u : 0u);
            if (flag != 0u) return;
            mode = 3u;
            value = 0xFFFFFFFFu;
        } else {
            mode = flag == 0u ? 0xBu : 0u;
            value = flag == 0u ? 0u : 0xFFFFFFFFu;
            if (index < 0xDu) {
                const u32 bit = 1u << index;
                if ((bit & 0x25Au) != 0u) {
                    give(ctx, bit);
                    mode = 5u;
                    value = 0xFFFFFFFFu;
                } else if ((bit & 0x1924u) != 0u) {
                    give(ctx, bit & 0x1924u);
                    mode = 0u;
                    value = 0xFFFFFFFFu;
                } else {
                    give(ctx, 0u);
                }
            } else {
                give(ctx, 1u);
            }
        }
    }
    tail_call(ctx, 0x08917ECCu, {self, mode, value});
}

// Updates the result from X (level +0x218, index +0x224, record table 0x08CF225C + index*72) and Y (+0x5C8): scales the level by
// 1/660, reports a negative index, bumps +0x21C / calls 0x089281E4 when the level is high, caps the scale at 1, copies the
// 72-byte record into the frame and calls 0x0891E2A8(result, X, frame); returns the result.
void func_0891E93C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0u);
    const u32 x = argument(ctx, 1u);
    const u32 y = argument(ctx, 2u);
    GuestFrame frame(ctx, 0x70u);
    float scale = float_at(rt, x + 0x218u) / 660.0f;
    if (s32_at(rt, x + 0x224u) < 0) {
        call(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
        call(rt, ctx, 0x08B1EFF8u, {given(ctx)});
        put(rt, x + 0x224u, 0u);
    }
    float level = float_at(rt, x + 0x218u);
    if (!(level < 30.0f)) {
        if (call(rt, ctx, 0x08918148u, {word(rt, y + 0x5C8u)}) != 0u) put8(rt, x + 0x22Cu, 1u);
        level = float_at(rt, x + 0x218u);
    }
    const bool flagged = !(level < 180.0f) && u8_at(rt, x + 0x22Cu) != 0u;
    if (flagged || 660.0f <= level) {
        const u32 next = word(rt, x + 0x21Cu) + 1u;
        const u32 target = word(rt, x + 0x1E0u);
        put(rt, x + 0x220u, 0u);
        put(rt, x + 0x21Cu, next);
        call(rt, ctx, 0x089281E4u, {target, 3u});
    }
    if (1.0f < scale) scale = 1.0f;
    const u32 record = 0x08CF225Cu + word(rt, x + 0x224u) * 72u;
    for (u32 i = 0u; i < 18u; ++i) put(rt, frame.at(i * 4u), word(rt, record + i * 4u));
    call(rt, ctx, 0x0891E2A8u, {result, x, frame.at(0u)},
         {scale, float_at(rt, record + 0x38u), float_at(rt, record + 0x14u), float_at(rt, record + 0x34u),
          float_at(rt, record + 0x3Cu)});
    give(ctx, result);
}

// Applies the bit copy described by the header byte at a1 (top two bits = kind, low six = mask) to the object a0
// (count at word(word(a0 + 4) + 0xC)) and the destination a2: kind 1 copies a1+1, kinds 0 and 2 copy from
// word(a0 + 0x20) + mask * count through 0x08B79A88, and kind 2 then patches the bytes flagged in the bitmap at a1+1.
void func_08938808(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 header = argument(ctx, 1);
    const u32 dst = argument(ctx, 2);
    const u32 bitmap = header + 1u;
    const u32 kind = u8_at(rt, header) >> 6;
    const u32 mask = u8_at(rt, header) & 0x3Fu;
    const u32 count = word(rt, word(rt, object + 4u) + 0xCu);
    if (kind == 1u) {
        give(ctx, 1u);
        tail_call(ctx, 0x08B79A88u, {dst, bitmap, count});
        return;
    }
    give(ctx, 2u);
    if (kind != 0u && kind != 2u) return;
    const u32 source_word = word(rt, object + 0x20u);
    if (kind == 0u) {
        tail_call(ctx, 0x08B79A88u, {dst, source_word + mask * count, count});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B79A88u, {dst, source_word + mask * count, count});
    const s32 total = signed_of(count);
    u32 src = bitmap + static_cast<u32>(total / 8);
    if ((count & 7u) != 0u) src += 1u;
    give(ctx, (count & 7u) != 0u ? 1u : 0u);
    for (s32 i = 0; i < total; ++i) {
        const u32 bits = u8_at(rt, bitmap + static_cast<u32>(i / 8));
        if (((bits >> (i % 8)) & 1u) != 0u) {
            put8(rt, dst + static_cast<u32>(i), u8_at(rt, src));
            src += 1u;
        }
    }
    if (total > 0) give(ctx, 0u);
}

} // namespace st_08917B60
} // namespace gt::game

GT_DECOMP(0x08917B60u, gt::game::st_08917B60::func_08917B60, gt::ReturnKind::Word);
GT_DECOMP(0x08918170u, gt::game::st_08917B60::func_08918170, gt::ReturnKind::Word);
GT_DECOMP(0x0891E93Cu, gt::game::st_08917B60::func_0891E93C, gt::ReturnKind::Word);
GT_DECOMP(0x08938808u, gt::game::st_08917B60::func_08938808, gt::ReturnKind::Word);
