// Structured rewrites of functions from 08B73D9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B73D9C_r2252 {

using namespace gt::game::structured;

namespace {

// A register the original leaves changed: it runs on into the next function without restoring it, or a callee saves it.
static u32 &kept_register_r2252(AllegrexContext &ctx, unsigned number) { return ctx.gpr[number]; }

} // namespace

// Introsort loop over 24-byte elements {word, word, vector at +8} compared by their vectors (0x08B8A72C):
// [first, last) with depth limit (a2). Fewer than 17 elements returns; at depth 0 falls back to heap sort 0x08B8BC08;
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
    u32 &kept = kept_register_r2252(ctx, 16u);
    if (word(rt, frame.at(0x24u)) == 0u) {
        give(ctx, 0u);  // the limit just tested
        call(rt, ctx, 0x08B8BC08u, {first, last, last, kept});
        return;
    }
    const Saved saved(rt, ctx, frame, {{16u, 0x30u}});
    put(rt, frame.at(0x28u), first + 8u);  // first element's vector, kept in this slot
    const auto less = [&](u32 left, u32 left_end, u32 right, u32 right_end) {
        return call(rt, ctx, 0x08B8A72Cu, {left, left_end, right, right_end}) != 0u;
    };
    const auto first_end = [&]() { return word(rt, word(rt, frame.at(0x28u)) + 4u); };
    u32 depth = limit;
    u32 iterations = 0u;
    for (;;) {
        const u32 half = static_cast<u32>(signed_of(count + (count >> 31)) >> 1);
        const u32 middle = first + half * 24u;
        const u32 tail = last - 0x18u;
        const auto middle_less_tail = [&]() {
            return less(word(rt, middle + 8u), word(rt, middle + 0xCu), word(rt, tail + 8u), word(rt, tail + 0xCu));
        };
        const auto first_less_tail = [&]() {
            return less(word(rt, first + 8u), first_end(), word(rt, tail + 8u), word(rt, tail + 0xCu));
        };
        --depth;
        u32 pivot;
        if (less(word(rt, first + 8u), first_end(), word(rt, middle + 8u), word(rt, middle + 0xCu))) {
            if (middle_less_tail()) pivot = middle;
            else if (first_less_tail()) pivot = tail;
            else pivot = first;
        } else {
            if (first_less_tail()) pivot = first;
            else if (middle_less_tail()) pivot = tail;
            else pivot = middle;
        }
        const u32 pivot_copy = frame.at(8u);
        const u32 pivot_high = word(rt, pivot + 4u);
        const u32 pivot_low = word(rt, pivot);
        put(rt, pivot_copy + 4u, pivot_high);
        put(rt, pivot_copy, pivot_low);
        const u32 bytes = (word(rt, pivot + 0xCu) - word(rt, pivot + 8u)) & ~1u;
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x18u), 0u);
        const u32 block = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const u32 capacity = block + bytes;
        put(rt, frame.at(0x10u), block);
        put(rt, frame.at(0x14u), block);
        const u32 source_begin = word(rt, pivot + 8u);
        const u32 source_end = word(rt, pivot + 0xCu);
        put(rt, frame.at(0x18u), capacity);
        const u32 end = call(rt, ctx, 0x08B8A654u, {source_begin, source_end, block, frame.at(1u)});
        put(rt, frame.at(0x14u), end);
        const u32 split = call(rt, ctx, 0x08B8B4A4u, {first, last, pivot_copy, capacity});
        kept = split;
        call(rt, ctx, 0x08B8A644u, {word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u)), frame.at(0u)});
        const u32 begin = word(rt, frame.at(0x10u));
        if (begin != 0u) {
            const u32 size = static_cast<u32>(signed_of(word(rt, frame.at(0x18u)) - begin) >> 1) * 2u;
            call(rt, ctx, 0x08A5BC54u, {begin, size, 4u});
        }
        call(rt, ctx, 0x08B8BF44u, {split, last, depth, split});
        count = count_between(split, word(rt, frame.at(0x20u)));
        last = split;
        give(ctx, count);
        if (signed_of(count) < 17) break;
        const u32 stop_at = word(rt, frame.at(0x24u));
        ++iterations;
        give(ctx, stop_at);
        if (stop_at == iterations) {
            call(rt, ctx, 0x08B8BC08u, {first, last, last, split});
            break;
        }
    }
    kept = word(rt, frame.at(0x30u));
}

} // namespace st_08B73D9C_r2252
} // namespace gt::game

GT_DECOMP(0x08B8BF44u, gt::game::st_08B73D9C_r2252::func_08B8BF44, gt::ReturnKind::Word);
