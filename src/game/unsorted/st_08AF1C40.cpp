// Structured rewrites of functions from 08AF1C40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Adds `object` to each of the self+0x298 buckets (0x14 bytes each from self+0x10, mask at +0x10, list at +8) whose mask
// shares a bit with `mask`. Each entry takes a slot from a chain of 0x88-byte blocks (current block at self+0xC, cursor at +0x10).
GT_FUNCTION(0x08AF1C40u, func_08AF1C40, Void, (Game &game, u32 self, u32 object, u32 mask)) {
    Frame frame(game, 0x30u);
    if (mask == 0u) return;
    const s32 buckets = s32_at(game, self + 0x298u);
    if (buckets <= 0) return;
    for (s32 bucket = 0; bucket != buckets; ++bucket) {
        const u32 entry = self + 0x10u + static_cast<u32>(bucket) * 0x14u;
        const u32 hit = word(game, entry + 0x10u) & mask;
        if (hit == 0u) {
            continue;
        }
        const u32 block = word(game, self + 0xCu);
        const u32 list = word(game, entry + 8u);
        if (block == 0u) {
            const u32 first_block = static_cast<u32>(gt_libc_malloc(game, 0x88u));
            put(game, self + 0x10u, first_block);
            put(game, self + 0xCu, first_block);
            const u32 cursor = word(game, self + 0x10u);
            put(game, self + 4u, first_block);
            put(game, self + 8u, cursor);
            put(game, first_block + 0x80u, 0u);
            put(game, first_block + 0x84u, 0u);
        } else if (word(game, self + 0x10u) == block + 0x80u) {
            const u32 fresh = static_cast<u32>(gt_libc_malloc(game, 0x88u));
            put(game, fresh + 0x84u, 0u);
            put(game, block + 0x84u, fresh);
            put(game, self + 0xCu, fresh);
            put(game, fresh + 0x80u, block);
            put(game, self + 0x10u, fresh);
        }
        const u32 slot = word(game, self + 0x10u);
        if (slot != 0u) put(game, slot + 4u, object);

        // Step the cursor, moving on to the next block when this one is used up.
        const u32 advanced = word(game, self + 0x10u) + 8u;
        const u32 current = word(game, self + 0xCu);
        put(game, self + 0x10u, advanced);
        if (advanced == current + 0x80u) {
            const u32 next = word(game, current + 0x84u);
            if (next != 0u) {
                put(game, self + 0x10u, next);
                put(game, self + 0xCu, next);
            }
        }
        put(game, self + 0x14u, word(game, self + 0x14u) + 1u);

        // Append the entry just filled to the bucket's list.
        const u32 cursor = word(game, self + 0x10u);
        u32 added = cursor - 8u;
        if (word(game, self + 0xCu) == cursor) added = word(game, cursor + 0x80u) + 0x78u;
        const u32 header = list + 4u;
        const u32 tail = word(game, header + 4u);
        put(game, header + 4u, added);
        if (tail != 0u) {
            put(game, tail, added);
        } else {
            put(game, list + 4u, added);
        }
        put(game, added, 0u);
        const u32 count = word(game, header + 8u) + 1u;
        put(game, header + 8u, count);
    }
}

// Runs four update steps (the third with this object and the second argument), then, if the byte at self+0x20 is set,
// ends in 0x08B58218(4).
GT_FUNCTION(0x08AF2238u, func_08AF2238, Word, (Game &game, u32 self, u32 second)) {
    u32 result = 0u;
    u32 flag = 0u;
    {
        Frame frame(game, 0x10u);
        func_08B569A0(game);
        func_08B564A8(game);
        func_08AF22A4(game, self, second);
        func_08B56940(game);
        flag = u8_at(game, self + 0x20u);
        result = flag;
    }
    if (flag != 0u) return func_08B58218(game, 4u);
    return result;
}

// Passes the object from 0x08AF26E4() on to 0x08AF1460; returns 0 when there is none.
GT_FUNCTION(0x08AF2724u, func_08AF2724, Word, (Game &game, u32 a0)) {
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        object = func_08AF26E4(game, a0);
    }
    if (object == 0u) {
        return 0u;
    }
    return func_08AF1460(game, object);
}

// Takes over the three words of the record from 0x08AF296C() (leaving zeros), runs 0x08C3F8BC on the first two,
// then frees the first if it is not null.
GT_FUNCTION(0x08AF2D20u, func_08AF2D20, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    const u32 record = func_08AF296C(game, a0);
    const u32 taken = frame.at(4u);  // three words, swapped with the record's
    put(game, taken + 4u, 0u);
    put(game, taken, 0u);
    put(game, taken + 8u, 0u);
    const u32 first = word(game, record);
    put(game, taken, first);
    put(game, record, 0u);
    for (u32 offset = 4u; offset <= 8u; offset += 4u) {
        const u32 value = word(game, record + offset);
        const u32 previous = word(game, taken + offset);
        put(game, taken + offset, value);
        put(game, record + offset, previous);
    }
    func_08C3F8BC(game, word(game, taken), word(game, taken + 4u));
    const u32 pending = word(game, taken);
    if (pending != 0u) gt_libc_free(game, pending);
}

// Fills the four floats at out+4..+0x10 from f12..f15: 2a-1, 1-2b, 2c-1, 1-2d.
GT_FUNCTION(0x08AF322Cu, func_08AF322C, Void, (Game &game, u32 out, float a, float b, float c, float d)) {
    put_float(game, out + 0x10u, d * -2.0f + 1.0f);
    put_float(game, out + 4u, (a + a) - 1.0f);
    put_float(game, out + 8u, b * -2.0f + 1.0f);
    put_float(game, out + 0xCu, (c + c) - 1.0f);
}

// With x = (f13 + f14) * f12 / 2 and y = (f15 + f16) / 2, returns (x - y) / (x * y + 1).
GT_FUNCTION(0x08AF3270u, func_08AF3270, Float, (Game &, float scale, float f1, float f2, float f3, float f4)) {
    const float x = psp_mul(f1 + f2, scale) * 0.5f;
    const float y = (f3 + f4) * 0.5f;
    return (x - y) / (psp_mul(x, y) + 1.0f);
}

// The constant 8.0.
GT_FUNCTION(0x08AF48BCu, func_08AF48BC, Float, (Game &)) {
    return 8.0f;
}

// The object's float at +0x38 divided by (float at +0x28 minus 1).
GT_FUNCTION(0x08AF49B4u, func_08AF49B4, Float, (Game &game, u32 object)) {
    return float_at(game, object + 0x38u) / (float_at(game, object + 0x28u) - 1.0f);
}

// The object's float at +0x38 divided by (float at +0x28 plus 1).
GT_FUNCTION(0x08AF49D0u, func_08AF49D0, Float, (Game &game, u32 object)) {
    return float_at(game, object + 0x38u) / (float_at(game, object + 0x28u) + 1.0f);
}

// The object's virtual function +8 fills a 0x40-byte stack record, from which 0x08AF4B0C computes the result.
GT_FUNCTION(0x08AF4B1Cu, func_08AF4B1C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x50u);
    call_virtual(game, object, 8u, {frame.at(0u), object});
    func_08AF4B0C(game, frame.at(0u));
}

// 0x08AF4BF8(1, 0xFFFF).
GT_FUNCTION(0x08AF4C60u, func_08AF4C60, Word, (Game &game)) {
    return func_08AF4BF8(game, 1u, 0xFFFFu);
}

// 0x08AF4F34(1, 0xFFFF).
GT_FUNCTION(0x08AF4F78u, func_08AF4F78, Word, (Game &game)) {
    return func_08AF4F34(game, 1u, 0xFFFFu);
}

} // namespace gt::game
