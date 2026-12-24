// Structured rewrites of functions from 08AF1C40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF1C40 {

using namespace gt::game::structured;

// Adds `object` to each of the self+0x298 buckets (0x14 bytes each from self+0x10, mask at +0x10, list at +8) whose mask
// shares a bit with `mask`. Each entry takes a slot from a chain of 0x88-byte blocks (current block at self+0xC, cursor at +0x10).
void func_08AF1C40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 mask = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (mask == 0u) return;
    const s32 buckets = s32_at(rt, self + 0x298u);
    if (buckets <= 0) return;
    for (s32 bucket = 0; bucket != buckets; ++bucket) {
        const u32 entry = self + 0x10u + static_cast<u32>(bucket) * 0x14u;
        const u32 hit = word(rt, entry + 0x10u) & mask;
        if (hit == 0u) {
            give(ctx, hit);
            continue;
        }
        const u32 block = word(rt, self + 0xCu);
        const u32 list = word(rt, entry + 8u);
        if (block == 0u) {
            const u32 first_block = call(rt, ctx, guest::malloc, {0x88u});
            put(rt, self + 0x10u, first_block);
            put(rt, self + 0xCu, first_block);
            const u32 cursor = word(rt, self + 0x10u);
            put(rt, self + 4u, first_block);
            put(rt, self + 8u, cursor);
            put(rt, first_block + 0x80u, 0u);
            put(rt, first_block + 0x84u, 0u);
        } else if (word(rt, self + 0x10u) == block + 0x80u) {
            const u32 fresh = call(rt, ctx, guest::malloc, {0x88u});
            put(rt, fresh + 0x84u, 0u);
            put(rt, block + 0x84u, fresh);
            put(rt, self + 0xCu, fresh);
            put(rt, fresh + 0x80u, block);
            put(rt, self + 0x10u, fresh);
        }
        const u32 slot = word(rt, self + 0x10u);
        if (slot != 0u) put(rt, slot + 4u, object);

        // Step the cursor, moving on to the next block when this one is used up.
        const u32 advanced = word(rt, self + 0x10u) + 8u;
        const u32 current = word(rt, self + 0xCu);
        put(rt, self + 0x10u, advanced);
        if (advanced == current + 0x80u) {
            const u32 next = word(rt, current + 0x84u);
            if (next != 0u) {
                put(rt, self + 0x10u, next);
                put(rt, self + 0xCu, next);
            }
        }
        put(rt, self + 0x14u, word(rt, self + 0x14u) + 1u);

        // Append the entry just filled to the bucket's list.
        const u32 cursor = word(rt, self + 0x10u);
        u32 added = cursor - 8u;
        if (word(rt, self + 0xCu) == cursor) added = word(rt, cursor + 0x80u) + 0x78u;
        const u32 header = list + 4u;
        const u32 tail = word(rt, header + 4u);
        put(rt, header + 4u, added);
        if (tail != 0u) {
            put(rt, tail, added);
        } else {
            put(rt, list + 4u, added);
        }
        put(rt, added, 0u);
        const u32 count = word(rt, header + 8u) + 1u;
        put(rt, header + 8u, count);
        give(ctx, count);
    }
}

// Runs four update steps (the third with this object and the second argument), then, if the byte at self+0x20 is set,
// ends in 0x08B58218(4).
void func_08AF2238(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    u32 flag = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B569A0u);
        call(rt, ctx, 0x08B564A8u);
        call(rt, ctx, 0x08AF22A4u, {self, second});
        call(rt, ctx, 0x08B56940u);
        flag = u8_at(rt, self + 0x20u);
        give(ctx, flag);
    }
    if (flag != 0u) tail_call(ctx, 0x08B58218u, {4u});
}

// Passes the object from 0x08AF26E4() on to 0x08AF1460; returns 0 when there is none.
void func_08AF2724(Runtime &rt, AllegrexContext &ctx) {
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08AF26E4u);
    }
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    tail_call(ctx, 0x08AF1460u, {object});
}

// Takes over the three words of the record from 0x08AF296C() (leaving zeros), runs 0x08C3F8BC on the first two,
// then frees the first if it is not null.
void func_08AF2D20(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 record = call(rt, ctx, 0x08AF296Cu);
    const u32 taken = frame.at(4u);  // three words, swapped with the record's
    put(rt, taken + 4u, 0u);
    put(rt, taken, 0u);
    put(rt, taken + 8u, 0u);
    const u32 first = word(rt, record);
    put(rt, taken, first);
    put(rt, record, 0u);
    for (u32 offset = 4u; offset <= 8u; offset += 4u) {
        const u32 value = word(rt, record + offset);
        const u32 previous = word(rt, taken + offset);
        put(rt, taken + offset, value);
        put(rt, record + offset, previous);
    }
    call(rt, ctx, 0x08C3F8BCu, {word(rt, taken), word(rt, taken + 4u), frame.at(0u)});
    const u32 pending = word(rt, taken);
    give(ctx, pending);
    if (pending != 0u) call(rt, ctx, guest::free, {pending});
}

// Fills the four floats at out+4..+0x10 from f12..f15: 2a-1, 1-2b, 2c-1, 1-2d.
void func_08AF322C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const float a = float_argument(ctx, 0);
    const float b = float_argument(ctx, 1);
    const float c = float_argument(ctx, 2);
    const float d = float_argument(ctx, 3);
    put_float(rt, out + 0x10u, d * -2.0f + 1.0f);
    put_float(rt, out + 4u, (a + a) - 1.0f);
    put_float(rt, out + 8u, b * -2.0f + 1.0f);
    put_float(rt, out + 0xCu, (c + c) - 1.0f);
}

// With x = (f13 + f14) * f12 / 2 and y = (f15 + f16) / 2, returns (x - y) / (x * y + 1).
void func_08AF3270(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_argument(ctx, 0);
    const float x = psp_mul(float_argument(ctx, 1) + float_argument(ctx, 2), scale) * 0.5f;
    const float y = (float_argument(ctx, 3) + float_argument(ctx, 4)) * 0.5f;
    give_float(ctx, (x - y) / (psp_mul(x, y) + 1.0f));
}

// The constant 8.0.
void func_08AF48BC(Runtime &rt, AllegrexContext &ctx) {
    give_float(ctx, 8.0f);
}

// The object's float at +0x38 divided by (float at +0x28 minus 1).
void func_08AF49B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give_float(ctx, float_at(rt, object + 0x38u) / (float_at(rt, object + 0x28u) - 1.0f));
}

// The object's float at +0x38 divided by (float at +0x28 plus 1).
void func_08AF49D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give_float(ctx, float_at(rt, object + 0x38u) / (float_at(rt, object + 0x28u) + 1.0f));
}

// The object's virtual function +8 fills a 0x40-byte stack record, from which 0x08AF4B0C computes the result.
void func_08AF4B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    call_virtual(rt, ctx, object, 8u, {frame.at(0u), object});
    call(rt, ctx, 0x08AF4B0Cu, {frame.at(0u)});
}

// 0x08AF4BF8(1, 0xFFFF).
void func_08AF4C60(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AF4BF8u, {1u, 0xFFFFu});
}

// 0x08AF4F34(1, 0xFFFF).
void func_08AF4F78(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AF4F34u, {1u, 0xFFFFu});
}

} // namespace st_08AF1C40
} // namespace gt::game

GT_DECOMP(0x08AF1C40u, gt::game::st_08AF1C40::func_08AF1C40, gt::ReturnKind::Word);
GT_DECOMP(0x08AF2238u, gt::game::st_08AF1C40::func_08AF2238, gt::ReturnKind::Word);
GT_DECOMP(0x08AF2724u, gt::game::st_08AF1C40::func_08AF2724, gt::ReturnKind::Word);
GT_DECOMP(0x08AF2D20u, gt::game::st_08AF1C40::func_08AF2D20, gt::ReturnKind::Word);
GT_DECOMP(0x08AF322Cu, gt::game::st_08AF1C40::func_08AF322C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF3270u, gt::game::st_08AF1C40::func_08AF3270, gt::ReturnKind::Float);
GT_DECOMP(0x08AF48BCu, gt::game::st_08AF1C40::func_08AF48BC, gt::ReturnKind::Float);
GT_DECOMP(0x08AF49B4u, gt::game::st_08AF1C40::func_08AF49B4, gt::ReturnKind::Float);
GT_DECOMP(0x08AF49D0u, gt::game::st_08AF1C40::func_08AF49D0, gt::ReturnKind::Float);
GT_DECOMP(0x08AF4B1Cu, gt::game::st_08AF1C40::func_08AF4B1C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF4C60u, gt::game::st_08AF1C40::func_08AF4C60, gt::ReturnKind::Word);
GT_DECOMP(0x08AF4F78u, gt::game::st_08AF1C40::func_08AF4F78, gt::ReturnKind::Word);
