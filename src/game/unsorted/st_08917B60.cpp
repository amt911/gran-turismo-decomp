// Structured rewrites of functions from 08917B60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Prepares the object through 0x08917888 / 0x08917898 / 0x089178A0, asks its virtual +0x24 for a second argument, and looks the
// given argument up with 0x088DA5F4; when the result has byte +0xB set it tail-calls 0x08917AB0(object).
GT_FUNCTION(0x08917B60u, func_08917B60, Void, (Game &game, u32 object, u32 given_argument)) {
    bool tail = false;
    {
        Frame frame(game, 0x10u);
        if (func_08917888(game, object) != 1u) {
            if (func_08917898(game, object) != 1u) {
                if (static_cast<s32>(call_virtual(game, object, 0x24u, {object, 0u}).v0) < 0) return;
                func_089178A0(game, object);
                const u32 second = call_virtual(game, object, 0x24u, {object, 0u}).v0;
                const u32 found = func_088DA5F4(game, given_argument, second);
                if (found != 0u) {
                    const u32 found_flag = u8_at(game, found + 0xBu);
                    tail = found_flag != 0u;
                }
            }
        }
    }
    if (tail) func_08917AB0(game, object);
}

// Chooses a mode (a1) and a value (a2) for the object from its kind (0x08917888/90/98), the index and the low byte of the flag,
// then tail-calls 0x08917ECC(object, mode, value).
GT_FUNCTION(0x08918170u, func_08918170, Void, (Game &game, u32 self, u32 index, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    u32 mode = 0u;
    u32 value = 0u;
    {
        Frame frame(game, 0x10u);
        if (func_08917888(game, self) != 0u) {
            if (index >= 0xFu) {
                mode = 3u;
                value = 0xFFFFFFFFu;
            } else {
                const u32 bit = 1u << index;
                if ((bit & 0x6485u) != 0u) {
                    mode = 0xBu;
                    value = 0u;
                } else if ((bit & 0xB72u) != 0u) {
                    mode = 0xBu;
                    value = 1u;
                } else {
                    mode = 3u;
                    value = 0xFFFFFFFFu;
                }
            }
        } else if (func_08917890(game, self) != 0u) {
            mode = 0xCu;
            value = 0xFFFFFFFFu;
        } else if (func_08917898(game, self) != 0u) {
            if (flag != 0u) return;
            mode = 3u;
            value = 0xFFFFFFFFu;
        } else {
            mode = flag == 0u ? 0xBu : 0u;
            value = flag == 0u ? 0u : 0xFFFFFFFFu;
            if (index < 0xDu) {
                const u32 bit = 1u << index;
                if ((bit & 0x25Au) != 0u) {
                    mode = 5u;
                    value = 0xFFFFFFFFu;
                } else if ((bit & 0x1924u) != 0u) {
                    mode = 0u;
                    value = 0xFFFFFFFFu;
                }
            }
        }
    }
    func_08917ECC(game, self, mode, value);
}

// Updates the result from X (level +0x218, index +0x224, record table 0x08CF225C + index*72) and Y (+0x5C8): scales the level by
// 1/660, reports a negative index, bumps +0x21C / calls 0x089281E4 when the level is high, caps the scale at 1, copies the
// 72-byte record into the frame and calls 0x0891E2A8(result, X, frame); returns the result.
GT_FUNCTION(0x0891E93Cu, func_0891E93C, Void, (Game &game, u32 result, u32 x, u32 y)) {
    Frame frame(game, 0x70u);
    float scale = float_at(game, x + 0x218u) / 660.0f;
    if (s32_at(game, x + 0x224u) < 0) {
        const u32 answer = func_08B1ED60(game, 0x08CF28A8u);
        func_08B1EFF8(game, answer);
        put(game, x + 0x224u, 0u);
    }
    float level = float_at(game, x + 0x218u);
    if (!(level < 30.0f)) {
        if (func_08918148(game, word(game, y + 0x5C8u)) != 0u) put8(game, x + 0x22Cu, 1u);
        level = float_at(game, x + 0x218u);
    }
    const bool flagged = !(level < 180.0f) && u8_at(game, x + 0x22Cu) != 0u;
    if (flagged || 660.0f <= level) {
        const u32 next = word(game, x + 0x21Cu) + 1u;
        const u32 target = word(game, x + 0x1E0u);
        put(game, x + 0x220u, 0u);
        put(game, x + 0x21Cu, next);
        func_089281E4(game, target, 3u);
    }
    if (1.0f < scale) scale = 1.0f;
    const u32 record = 0x08CF225Cu + word(game, x + 0x224u) * 72u;
    for (u32 i = 0u; i < 18u; ++i) put(game, frame.at(i * 4u), word(game, record + i * 4u));
    func_0891E2A8(game, result, x, frame.at(0u), scale);
}

// Applies the bit copy described by the header byte at a1 (top two bits = kind, low six = mask) to the object a0
// (count at word(word(a0 + 4) + 0xC)) and the destination a2: kind 1 copies a1+1, kinds 0 and 2 copy from
// word(a0 + 0x20) + mask * count through 0x08B79A88, and kind 2 then patches the bytes flagged in the bitmap at a1+1.
GT_FUNCTION(0x08938808u, func_08938808, Void, (Game &game, u32 object, u32 header, u32 dst)) {
    const u32 bitmap = header + 1u;
    const u32 kind = u8_at(game, header) >> 6;
    const u32 mask = u8_at(game, header) & 0x3Fu;
    const u32 count = word(game, word(game, object + 4u) + 0xCu);
    if (kind == 1u) {
        gt_libc_memcpy(game, dst, bitmap, count);
        return;
    }
    if (kind != 0u && kind != 2u) return;
    const u32 source_word = word(game, object + 0x20u);
    if (kind == 0u) {
        gt_libc_memcpy(game, dst, source_word + mask * count, count);
        return;
    }
    Frame frame(game, 0x10u);
    gt_libc_memcpy(game, dst, source_word + mask * count, count);
    const s32 total = signed_of(count);
    u32 src = bitmap + static_cast<u32>(total / 8);
    if ((count & 7u) != 0u) src += 1u;
    for (s32 i = 0; i < total; ++i) {
        const u32 bits = u8_at(game, bitmap + static_cast<u32>(i / 8));
        if (((bits >> (i % 8)) & 1u) != 0u) {
            put8(game, dst + static_cast<u32>(i), u8_at(game, src));
            src += 1u;
        }
    }
}

} // namespace gt::game
