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

// (scene, holder): passes every pair of differing non-zero words of the two objects to 0x08B79A88 with its byte from 0x08D72BB4.
// Gives 0 if scene+0x74 is set, else a difference of holder and scene fields; a wrong table byte ends in 0x08B77B04, then 0x08B73ED0.
void func_08B73D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 scene = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sizes = 0x08D72BB4u;
    const u32 sizes_end = 0x08D72CE6u;
    const auto abort_with = [&](u32 value) {
        kept_register_r2252(ctx, 20u) = holder;
        kept_register_r2252(ctx, 21u) = scene;
        kept_register_r2252(ctx, 22u) = 0x08D70000u;
        give(ctx, 4u);
        call(rt, ctx, 0x08B77B04u, {value});
        call(rt, ctx, 0x08B73ED0u);  // the original falls through into the next function
    };
    if (word(rt, holder + 0x74u) == 0u) {
        if (u8_at(rt, sizes + 0x1Du) != 4u) {
            abort_with(word(rt, holder + 0x4CCu));
            return;
        }
        put(rt, frame.at(0u), word(rt, holder + 0x4CCu));
        put(rt, holder + 0x74u, frame.at(0u));
    }
    u32 target = scene;
    u32 source = holder;
    for (u32 size = sizes; size != sizes_end; ++size) {
        const u32 from = word(rt, source);
        const u32 to = word(rt, target);
        if (from != 0u && to != 0u && to != from) call(rt, ctx, 0x08B79A88u, {to, from, u8_at(rt, size)});
        target += 4u;
        source += 4u;
    }
    if (word(rt, scene + 0x74u) != 0u) {
        give(ctx, 0u);
        return;
    }
    if (u8_at(rt, sizes + 0x1Du) != 4u) {
        kept_register_r2252(ctx, 16u) = source;
        kept_register_r2252(ctx, 17u) = target;
        kept_register_r2252(ctx, 18u) = sizes_end;
        kept_register_r2252(ctx, 19u) = sizes_end;
        abort_with(word(rt, holder + 0x74u));
        return;
    }
    give(ctx, word(rt, word(rt, holder + 0x74u)) - word(rt, scene + 0x4CCu) + word(rt, holder + 0x4E4u));
}

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8 (7 is returned as is); else 0x08B77B04(target), then 0x08B75710.
void func_08B7564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x9F0u);
    u32 mode;
    for (;;) {
        const u32 failed = call(rt, ctx, 0x08B7394Cu, {target, frame.at(0u)});
        mode = word(rt, target + 0x4D0u) != word(rt, source + 0x10u) ? 0u : 4u;
        if (failed != 0u) {
            give(ctx, 2u);
            return;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 answer = call_pointer(rt, ctx, callback,
                                            {1u, mode | 2u, word(rt, source), word(rt, source + 4u), source, target});
            if (answer == 7u) return;
            give(ctx, 2u);
            if (answer != 8u) return;
        } else {
            give(ctx, 0u);
        }
        if (mode != 0u) break;
        call(rt, ctx, 0x08B75204u, {target, frame.at(0u)});
    }
    kept_register_r2252(ctx, 16u) = mode;
    kept_register_r2252(ctx, 17u) = target;
    kept_register_r2252(ctx, 18u) = source;
    kept_register_r2252(ctx, 19u) = 8u;
    kept_register_r2252(ctx, 20u) = 7u;
    call(rt, ctx, 0x08B77B04u, {target});
    call(rt, ctx, 0x08B75710u);  // the original falls through into the next function
}

// Walks the list at reent+0x148 (reent from 0x08B79E68): each block has a count at +4, handlers at +8+4i, their argument
// words at +0x88+4i and a bitmask at +0x108. Handlers run from last to first, with (status, word) when their bit is set,
// else with no argument of their own. Then 0x08B77654(status), and on into 0x08B77E28 should that return.
void func_08B77D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 status = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    u32 &kept_status = kept_register_r2252(ctx, 23u);
    kept_status = status;
    const u32 reent = call(rt, ctx, 0x08B79E68u);
    u32 &block = kept_register_r2252(ctx, 20u);
    for (block = word(rt, reent + 0x148u); block != 0u; block = word(rt, block)) {
        kept_register_r2252(ctx, 30u) = 1u;
        u32 &count = kept_register_r2252(ctx, 22u);
        count = word(rt, block + 4u);
        u32 &arguments = kept_register_r2252(ctx, 21u);
        arguments = block + 0x88u;
        const s32 last = signed_of(count) - 1;
        if (last < 0) continue;
        u32 &slot = kept_register_r2252(ctx, 17u);
        u32 &argument_slot = kept_register_r2252(ctx, 18u);
        u32 &bit = kept_register_r2252(ctx, 16u);
        u32 &done = kept_register_r2252(ctx, 19u);
        slot = block + 8u + static_cast<u32>(last) * 4u;
        argument_slot = arguments + static_cast<u32>(last) * 4u;
        bit = 1u << (static_cast<u32>(last) & 31u);
        done = 0u;
        do {
            const bool with_word = (word(rt, arguments + 0x80u) & bit) != 0u;
            const u32 handler = word(rt, slot);
            ++done;
            if (with_word) {
                call_pointer(rt, ctx, handler, {status, word(rt, argument_slot)});
                bit = static_cast<u32>(signed_of(bit) >> 1);
            } else {
                bit = static_cast<u32>(signed_of(bit) >> 1);
                call_pointer(rt, ctx, handler);
            }
            slot -= 4u;
            argument_slot -= 4u;
        } while (done != count);
    }
    call(rt, ctx, 0x08B77654u, {status});
    call(rt, ctx, 0x08B77E28u);
}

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

// Inserts `count` copies of the 8-byte value at `value` before `position` of the vector (begin, end, end of storage at +0, +4, +8).
// The tail moves up in place when there is room; otherwise everything goes to a new block and the old one is freed.
void func_08B931BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 count_slot = frame.at(0x20u);
    put(rt, count_slot, count);
    if (count == 0u) return;
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 finish = word(rt, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(capacity_end - finish) >> 3);
    if (room >= count) {
        const u32 value_copy = frame.at(0xCu);
        const u32 value_high = word(rt, value + 4u);
        const u32 value_low = word(rt, value);
        const u32 after = static_cast<u32>(signed_of(finish - position) >> 3);
        put(rt, value_copy, value_low);
        put(rt, value_copy + 4u, value_high);
        give(ctx, finish - position);
        if (count < after) {
            call(rt, ctx, 0x08B8E770u, {finish - count * 8u, finish, finish, frame.at(6u)});
            const u32 inserted = word(rt, count_slot);
            const u32 old_finish = word(rt, vector + 4u);
            const u32 tail_start = finish - inserted * 8u;
            const u32 new_finish = old_finish + inserted * 8u;
            const s32 moved = signed_of(tail_start - position) >> 3;
            put(rt, vector + 4u, new_finish);
            u32 to = finish;
            u32 last_low = new_finish;
            for (s32 i = 0; i < moved; ++i) {
                const u32 from = tail_start - static_cast<u32>(i) * 8u - 8u;
                last_low = word(rt, from);
                const u32 high = word(rt, from + 4u);
                to -= 8u;
                put(rt, to, last_low);
                put(rt, to + 4u, high);
            }
            give(ctx, last_low);
            call(rt, ctx, 0x08B92974u, {position, position + word(rt, count_slot) * 8u, value_copy});
        } else {
            call(rt, ctx, 0x08B92BF8u, {finish, count - after, value_copy, frame.at(5u)});
            const u32 added = (word(rt, count_slot) - after) * 8u;
            const u32 new_finish = word(rt, vector + 4u) + added;
            put(rt, vector + 4u, new_finish);
            give(ctx, added);
            call(rt, ctx, 0x08B92BC0u, {position, finish, new_finish, frame.at(4u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + after * 8u);
            give(ctx, after * 8u);
            call(rt, ctx, 0x08B92974u, {position, finish, value_copy});
        }
        return;
    }
    u32 start = word(rt, vector);
    u32 size = static_cast<u32>(signed_of(finish - start) >> 3);
    u32 requested = count;
    const u32 size_slot = frame.at(8u);
    put(rt, size_slot, size);
    if (0x1FFFFFFFu - size < count) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F600u, position, count, size, start});
        // should it return, the original goes on with these registers as the callee left them
        requested = argument(ctx, 2);
        size = argument(ctx, 3);
        start = argument(ctx, 4);
    }
    // Grow by the larger of the current size and the count.
    const u32 length = size + word(rt, size < requested ? count_slot : size_slot);
    u32 bytes = 0u;
    u32 block = 0u;
    u32 old_start = start;
    give(ctx, length < size ? 1u : 0u);
    if (length < size || length != 0u) {
        bytes = length < size ? 0xFFFFFFF8u : length * 8u;
        block = call(rt, ctx, guest::malloc, {bytes});
        old_start = word(rt, vector);
    }
    const u32 copied = call(rt, ctx, 0x08B92B58u, {old_start, position, block, frame.at(3u)});
    call(rt, ctx, 0x08B92B90u, {copied, word(rt, count_slot), value, frame.at(2u)});
    const u32 inserted_count = word(rt, count_slot);
    const u32 old_finish = word(rt, vector + 4u);
    const u32 new_finish = call(rt, ctx, 0x08B92B58u, {position, old_finish, inserted_count * 8u + copied, frame.at(1u)});
    call(rt, ctx, 0x08B8E584u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_block = word(rt, vector);
    const u32 storage_end = block + bytes;
    give(ctx, storage_end);
    if (old_block != 0u) {
        call(rt, ctx, guest::free, {old_block});
        give(ctx, storage_end);
    }
    put(rt, vector + 8u, storage_end);
    put(rt, vector + 4u, new_finish);
    put(rt, vector, block);
}

// Allocates a block for `length` characters (argument 0) with room for `capacity` (argument 1): grows to at least double,
// rounds large blocks up to whole pages, and stores the length at block+4. Calls 0x08B5ADDC when length exceeds the maximum.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    u32 length = argument(ctx, 0);
    u32 wanted = length;
    u32 capacity = argument(ctx, 1);
    u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (max_length < length) {
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F670u, capacity, max_length});
        // should it return, the original goes on with these registers as the callee left them
        wanted = argument(ctx, 0);
        capacity = argument(ctx, 1);
        max_length = argument(ctx, 2);
    }
    if (capacity < wanted && wanted < capacity * 2u) length = capacity * 2u;
    const u32 size = length + 0x1Du;
    u32 request = length + 0xDu;
    if (size >= 0x1001u && capacity < length) {
        length += 0x1000u - (size & 0xFFFu);
        request = length + 0xDu;
        if (max_length < length) {
            length = max_length;
            request = 0x40000009u;
        }
    }
    u32 block = 0u;
    give(ctx, block);
    if (request != 0u) block = call(rt, ctx, 0x08B35DA0u, {request, capacity, max_length});
    put(rt, block + 4u, length);
}

} // namespace st_08B73D9C_r2252
} // namespace gt::game

GT_DECOMP(0x08B73D9Cu, gt::game::st_08B73D9C_r2252::func_08B73D9C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7564Cu, gt::game::st_08B73D9C_r2252::func_08B7564C, gt::ReturnKind::Word);
GT_DECOMP(0x08B77D5Cu, gt::game::st_08B73D9C_r2252::func_08B77D5C, gt::ReturnKind::Void);
GT_DECOMP(0x08B8BF44u, gt::game::st_08B73D9C_r2252::func_08B8BF44, gt::ReturnKind::Word);
GT_DECOMP(0x08B931BCu, gt::game::st_08B73D9C_r2252::func_08B931BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B93B20u, gt::game::st_08B73D9C_r2252::func_08B93B20, gt::ReturnKind::Word);
