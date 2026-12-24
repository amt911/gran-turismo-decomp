// Structured rewrites of functions from 08C3E4E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C3E4E8 {

using namespace gt::game::structured;

// Partial sort of the 8-byte pairs: heaps [first a0, middle a1), swaps into it every later pair up to last (a2) that orders
// before the top, then sorts the heap with 0x08C3E450. 0x08C3E380 sifts one pair down.
void func_08C3E4E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const u32 spare = argument(ctx, 3);  // handed on to the first sift
    u32 cursor = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        // When both loops are skipped, the tail call gets the caller's s0 as its third argument.
        const Saved saved(rt, ctx, frame, {{16u, 0u}});
        cursor = word(rt, frame.at(0u));
        const s32 bytes = signed_of(middle - first);
        const u32 count = static_cast<u32>(bytes >> 3);
        if (bytes >= 16) {
            const s32 last_parent = static_cast<s32>(count - 2u) / 2;
            cursor = first + static_cast<u32>(last_parent) * 8u;
            for (s32 index = last_parent; index >= 0; --index) {
                const u32 low = word(rt, cursor), high = word(rt, cursor + 4u);
                call(rt, ctx, 0x08C3E380u, {first, static_cast<u32>(index), count, spare, low, high, cursor});
                cursor -= 8u;
            }
        }
        if (middle < last) {
            cursor = middle;
            while (cursor < last) {
                const s32 high = s32_at(rt, cursor + 4u);
                const s32 top_high = s32_at(rt, first + 4u);
                if (top_high < high || (high == top_high && word(rt, first) < word(rt, cursor))) {
                    const u32 top_low = word(rt, first);
                    const u32 top_word = word(rt, first + 4u);
                    const u32 low = word(rt, cursor);
                    const u32 value_high = word(rt, cursor + 4u);
                    put(rt, cursor, top_low);
                    put(rt, cursor + 4u, top_word);
                    call(rt, ctx, 0x08C3E380u, {first, 0u, count, static_cast<u32>(high), low, value_high, cursor});
                }
                cursor += 8u;
            }
        }
    }
    tail_call(ctx, 0x08C3E450u, {first, middle, cursor});
}

// out (a0) = in (a2) * matrix (a1), 3x3 floats. When out is in, all three components are computed before storing and v0 is
// left with the bits of out.x; otherwise each component is stored before the next one reads in and matrix again.
void func_08C468E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 matrix = argument(ctx, 1);
    const u32 in = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (out == in) {
        const float x = float_at(rt, out);
        const float y = float_at(rt, out + 4u);
        const float z = float_at(rt, out + 8u);
        const float new_x = psp_mul(x, float_at(rt, matrix)) + 0.0f
            + psp_mul(y, float_at(rt, matrix + 0xCu)) + psp_mul(z, float_at(rt, matrix + 0x18u));
        const float new_y = psp_mul(x, float_at(rt, matrix + 4u)) + 0.0f
            + psp_mul(y, float_at(rt, matrix + 0x10u)) + psp_mul(z, float_at(rt, matrix + 0x1Cu));
        const float new_z = psp_mul(x, float_at(rt, matrix + 8u)) + 0.0f
            + psp_mul(y, float_at(rt, matrix + 0x14u)) + psp_mul(z, float_at(rt, matrix + 0x20u));
        put(rt, frame.at(0x18u), bits_of(new_x));
        put(rt, frame.at(0x1Cu), bits_of(new_y));
        put(rt, frame.at(0x20u), bits_of(new_z));
        put_float(rt, out, new_x);
        put_float(rt, out + 8u, new_z);
        put_float(rt, out + 4u, new_y);
        give(ctx, bits_of(new_x));
        return;
    }
    for (u32 column = 0u; column < 3u; ++column) {
        const u32 offset = column * 4u;
        const float value = psp_mul(float_at(rt, in), float_at(rt, matrix + offset)) + 0.0f
            + psp_mul(float_at(rt, in + 4u), float_at(rt, matrix + 0xCu + offset))
            + psp_mul(float_at(rt, in + 8u), float_at(rt, matrix + 0x18u + offset));
        put_float(rt, out + offset, value);
    }
}

// Reserves room for `count` 16-bit elements in the vector {begin, end, capacity end} a0: moves them to a new block
// and frees the old one. A negative count raises the length error 0x08B5ADDC; no allocation is made for a count of 0.
void func_08C4A4AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) < 0) {
        count = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB4AECu}).a1;  // the original goes on with a1 as the callee left it
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 1);
    if (!(capacity < count)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 1);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 2u;
        block = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08C499C0u, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C499B0u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, vector);
    if (old_block != 0u) {
        give(ctx, size * 2u);
        call(rt, ctx, guest::free, {old_block});
    }
    const u32 new_end = block + size * 2u;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, new_end);
}

// reserve(vector {begin, end, capacity end}, wanted) for 16-byte elements: moves them to new storage when the capacity
// is below `wanted`; more than 0x0FFFFFFF elements raises the length error 0x08B5ADDC.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) {
        wanted = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu}).a1;  // the original goes on with a1 as the callee left it
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (!(capacity < wanted)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C4F218u, {old_begin, old_end, frame.at(1u)});
    const u32 old_storage = word(rt, vector);
    if (old_storage != 0u) {
        give(ctx, size * 16u);
        call(rt, ctx, guest::free, {old_storage});
    }
    const u32 new_end = storage + size * 16u;
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, new_end);
}

} // namespace st_08C3E4E8
} // namespace gt::game

GT_DECOMP(0x08C3E4E8u, gt::game::st_08C3E4E8::func_08C3E4E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C468E4u, gt::game::st_08C3E4E8::func_08C468E4, gt::ReturnKind::Word);
GT_DECOMP(0x08C4A4ACu, gt::game::st_08C3E4E8::func_08C4A4AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F32Cu, gt::game::st_08C3E4E8::func_08C4F32C, gt::ReturnKind::Word);
