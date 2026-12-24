// Structured rewrites of functions from 08934238 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08934238 {

using namespace gt::game::structured;

namespace {

// The first callee-saved register: callees read it as a left-over, so these bodies keep the original's value in it.
static u32 &kept_register_r2190(AllegrexContext &ctx) { return ctx.gpr[16]; }

} // namespace

// Multiplies the 3x3 matrix at a1 (stored by columns) by the vector at a2 and writes the vector to a0.
void func_08B4AB04(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 matrix = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 offset = row * 4u;
        const u32 row_address = matrix + offset;
        const float sum = psp_mul(float_at(rt, row_address), float_at(rt, vector)) +
                          psp_mul(float_at(rt, row_address + 0xCu), float_at(rt, vector + 4u)) +
                          psp_mul(float_at(rt, row_address + 0x18u), float_at(rt, vector + 8u));
        put_float(rt, result + offset, sum);
    }
}

// Introsort loop over 24-byte elements {word, word, vector at +8} compared by their vectors (0x08B8A72C):
// [first, last) with depth limit (a2). Fewer than 17 elements returns 1; at depth 0 falls back to heap sort 0x08B8BC08;
// otherwise copies the median of first/middle/last to a frame element, partitions with 0x08B8B4A4, frees the copy, recurses
// on the upper part and loops on the lower one.
void func_08B8BF44(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    u32 last = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const auto count_between = [](u32 high, u32 low) {
        return static_cast<u32>(signed_of(high - low) >> 3) * 0xAAAAAAABu;
    };
    u32 count = count_between(last, first);
    put(rt, frame.at(0x24u), limit);  // the original keeps the limit in this slot for the loop
    put(rt, frame.at(0x20u), first);
    if (signed_of(count) < 17) {
        give(ctx, 1u);  // the failed `count < 17` test
        return;
    }
    // The fourth argument of the heap sort is whatever the caller keeps here; the recursion sets it to the split.
    u32 &kept = kept_register_r2190(ctx);
    if (limit == 0u) {
        call(rt, ctx, 0x08B8BC08u, {first, last, last, kept});
        return;
    }
    const Saved saved(rt, ctx, frame, {{16u, 0x30u}});
    put(rt, frame.at(0x28u), first + 8u);  // first element's vector, kept in this slot
    const auto less = [&](u32 left, u32 right) {
        return call(rt, ctx, 0x08B8A72Cu, {word(rt, left + 8u), word(rt, left + 0xCu), word(rt, right + 8u), word(rt, right + 0xCu)}) != 0u;
    };
    u32 depth = limit;
    u32 iterations = 0u;
    for (;;) {
        const u32 half = static_cast<u32>(signed_of(count + (count >> 31)) >> 1);
        const u32 middle = first + half * 24u;
        const u32 tail = last - 0x18u;
        --depth;
        u32 pivot;
        if (less(first, middle)) {
            if (less(middle, tail)) pivot = middle;
            else if (less(first, tail)) pivot = tail;
            else pivot = first;
        } else {
            if (less(first, tail)) pivot = first;
            else if (less(middle, tail)) pivot = tail;
            else pivot = middle;
        }
        const u32 pivot_copy = frame.at(8u);
        put(rt, pivot_copy + 4u, word(rt, pivot + 4u));
        put(rt, pivot_copy, word(rt, pivot));
        const u32 bytes = (word(rt, pivot + 0xCu) - word(rt, pivot + 8u)) & ~1u;
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x18u), 0u);
        const u32 block = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const u32 capacity = block + bytes;
        put(rt, frame.at(0x10u), block);
        put(rt, frame.at(0x14u), block);
        put(rt, frame.at(0x18u), capacity);
        const u32 end = call(rt, ctx, 0x08B8A654u, {word(rt, pivot + 8u), word(rt, pivot + 0xCu), block, frame.at(1u)});
        put(rt, frame.at(0x14u), end);
        const u32 split = call(rt, ctx, 0x08B8B4A4u, {first, last, pivot_copy, capacity});
        call(rt, ctx, 0x08B8A644u, {word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u)), frame.at(0u)});
        const u32 begin = word(rt, frame.at(0x10u));
        if (begin != 0u) {
            const u32 size = static_cast<u32>(signed_of(word(rt, frame.at(0x18u)) - begin) >> 1) * 2u;
            call(rt, ctx, 0x08A5BC54u, {begin, size, 4u});
        }
        kept = split;
        call(rt, ctx, 0x08B8BF44u, {split, last, depth, split});
        count = count_between(split, first);
        last = split;
        if (signed_of(count) < 17) {
            give(ctx, count);
            break;
        }
        ++iterations;
        if (word(rt, frame.at(0x24u)) == iterations) {
            call(rt, ctx, 0x08B8BC08u, {first, last, last, split});
            break;
        }
    }
    kept = word(rt, frame.at(0x30u));
}

// Constructs `count` (a1) records of 0x1C bytes at a0 as copies of the record at a2 (a word and two vectors of 2-byte elements).
// The count is kept at frame+0x10 before the first copy and checked again at the end of each record; it is left in v0.
void func_08BDE5B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    if (count == 0u) return;
    put(rt, frame.at(0x10u), count);
    u32 record = records;
    u32 index = 0u;
    do {
        ++index;
        if (record != 0u) {
            put(rt, record, word(rt, source));
            const u32 source_end = word(rt, source + 8u);
            const u32 source_begin = word(rt, source + 4u);
            put(rt, record + 8u, 0u);
            const s32 elements = signed_of(source_end - source_begin) >> 1;
            put(rt, record + 4u, 0u);
            put(rt, record + 0xCu, 0u);
            u32 bytes = 0u;
            u32 buffer = 0u;
            if (elements != 0) {
                bytes = static_cast<u32>(elements) * 2u;
                buffer = call(rt, ctx, guest::malloc, {bytes});
            }
            put(rt, record + 8u, buffer);
            put(rt, record + 4u, buffer);
            put(rt, record + 0xCu, buffer + bytes);
            give(ctx, buffer + bytes);
            const u32 end = call(rt, ctx, 0x08BDD8D8u, {word(rt, source + 4u), word(rt, source + 8u), buffer, frame.at(1u)});
            put(rt, record + 8u, end);
            const u32 second_source_end = word(rt, source + 0x14u);
            const u32 second_source_begin = word(rt, source + 0x10u);
            put(rt, record + 0x14u, 0u);
            const s32 second_elements = signed_of(second_source_end - second_source_begin) >> 1;
            put(rt, record + 0x10u, 0u);
            put(rt, record + 0x18u, 0u);
            u32 second_bytes = 0u;
            u32 second_buffer = 0u;
            if (second_elements != 0) {
                second_bytes = static_cast<u32>(second_elements) * 2u;
                second_buffer = call(rt, ctx, guest::malloc, {second_bytes});
            }
            put(rt, record + 0x14u, second_buffer);
            put(rt, record + 0x10u, second_buffer);
            put(rt, record + 0x18u, second_buffer + second_bytes);
            give(ctx, second_buffer + second_bytes);
            const u32 second_end = call(rt, ctx, 0x08BDD910u, {word(rt, source + 0x10u), word(rt, source + 0x14u), second_buffer, frame.at(0u)});
            put(rt, record + 0x14u, second_end);
        }
        record += 0x1Cu;
    } while (word(rt, frame.at(0x10u)) != index);
    give(ctx, word(rt, frame.at(0x10u)));
}

} // namespace st_08934238
} // namespace gt::game

GT_DECOMP(0x08B4AB04u, gt::game::st_08934238::func_08B4AB04, gt::ReturnKind::Word);
GT_DECOMP(0x08B8BF44u, gt::game::st_08934238::func_08B8BF44, gt::ReturnKind::Word);
GT_DECOMP(0x08BDE5B0u, gt::game::st_08934238::func_08BDE5B0, gt::ReturnKind::Word);
