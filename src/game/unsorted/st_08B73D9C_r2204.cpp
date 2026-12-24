// Structured rewrites of functions from 08B73D9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B73D9C_r2204 {

using namespace gt::game::structured;

namespace {

// The first callee-saved register: callees read it as a left-over, so the body below keeps the original's value in it.
static u32 &kept_register_r2204(AllegrexContext &ctx) { return ctx.gpr[16]; }

} // namespace

// Copies each non-null, different field of the holder's block table into the scene's (306 entries, sizes in the byte table
// 0x08D72BB4). a0 = scene, a1 = holder. Returns 0 if the scene's +0x74 is set, else **holder+0x74 - scene+0x4CC + holder+0x4E4.
void func_08B73D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 scene = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sizes = 0x08D72BB4u;
    const u32 sizes_end = 0x08D72CE6u;
    if (word(rt, holder + 0x74u) == 0u) {
        const u32 kind = u8_at(rt, sizes + 0x1Du);
        const u32 value = word(rt, holder + 0x4CCu);
        if (kind != 4u) {
            give(ctx, 4u);
            call(rt, ctx, 0x08B77B04u, {value});
            return;
        }
        put(rt, frame.at(0u), value);
        put(rt, holder + 0x74u, frame.at(0u));
    }
    u32 target = scene;
    u32 source = holder;
    for (u32 size = sizes; size != sizes_end; ++size) {
        const u32 from = word(rt, source);
        const u32 to = word(rt, target);
        if (from != 0u && to != 0u && to != from) call(rt, ctx, guest::memcpy, {to, from, u8_at(rt, size)});
        target += 4u;
        source += 4u;
    }
    if (word(rt, scene + 0x74u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 kind = u8_at(rt, sizes + 0x1Du);
    const u32 field = word(rt, holder + 0x74u);
    if (kind != 4u) {
        give(ctx, 4u);
        call(rt, ctx, 0x08B77B04u, {field});
        return;
    }
    const u32 offset = word(rt, field) - word(rt, scene + 0x4CCu);
    give(ctx, offset + word(rt, holder + 0x4E4u));
}

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8.
void func_08B7564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x9F0u);
    for (;;) {
        const u32 failed = call(rt, ctx, 0x08B7394Cu, {target, frame.at(0u)});
        const u32 current = word(rt, target + 0x4D0u);
        const u32 mode = current != word(rt, source + 0x10u) ? 0u : 4u;
        if (failed != 0u) {
            give(ctx, 2u);
            return;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 answer = call_pointer(rt, ctx, callback,
                                            {1u, mode | 2u, word(rt, source), word(rt, source + 4u), source, target});
            if (answer == 7u) {
                give(ctx, answer);
                return;
            }
            if (answer != 8u) {
                give(ctx, 2u);
                return;
            }
        }
        if (mode != 0u) {
            call(rt, ctx, 0x08B77B04u, {target});
            return;
        }
        call(rt, ctx, 0x08B75204u, {target, frame.at(0u)});
    }
}

// Walks the list at reent+0x148 (reent from 0x08B79E68): each block has a count at +4, handlers at +8+4i, their argument
// words at +0x88+4i and a bitmask at +0x108. Handlers run from last to first, with (status, word) when their bit is set,
// else with no argument of their own. Then 0x08B77654(status), and on into 0x08B77E28 should that return.
void func_08B77D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 status = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reent = call(rt, ctx, 0x08B79E68u);
    for (u32 block = word(rt, reent + 0x148u); block != 0u; block = word(rt, block)) {
        const s32 count = signed_of(word(rt, block + 4u));
        s32 index = count - 1;
        if (index < 0) continue;
        const u32 arguments = block + 0x88u;
        u32 slot = block + 8u + static_cast<u32>(index) * 4u;
        u32 argument_slot = arguments + static_cast<u32>(index) * 4u;
        s32 bit = signed_of(1u << (static_cast<u32>(index) & 31u));
        for (s32 done = 0; done != count;) {
            const bool with_argument = (word(rt, arguments + 0x80u) & static_cast<u32>(bit)) != 0u;
            const u32 handler = word(rt, slot);
            ++done;
            if (with_argument) {
                call_pointer(rt, ctx, handler, {status, word(rt, argument_slot)});
            } else {
                call_pointer(rt, ctx, handler);
            }
            bit >>= 1;
            slot -= 4u;
            argument_slot -= 4u;
        }
    }
    call(rt, ctx, 0x08B77654u, {status});
    call(rt, ctx, 0x08B77E28u);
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
    u32 &kept = kept_register_r2204(ctx);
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

// Merges the sorted 8-byte elements [first, middle) and [middle, last) (lengths len1, len2) using buffer: a half that fits is
// parked and merged (0x08BF9DBC / 0x08BF9C34), else both are cut, the middle rotated and each side merged by recursion.
void func_08BFA3E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const s32 len1 = signed_of(argument(ctx, 3));
    const s32 len2 = signed_of(argument(ctx, 4));
    const u32 buffer = argument(ctx, 5);
    const u32 size = argument(ctx, 6);
    const u32 extra = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), last);
    if (len2 < len1) {
        if (signed_of(size) < len2) {
            u32 first_cut, second_cut, new_middle;
            s32 left1, left2;
            if (len1 != 0) {
                left1 = len1 / 2;
                first_cut = first + left1 * 8u;
                second_cut = call(rt, ctx, 0x08BFA370u, {middle, last, first_cut});
                left2 = signed_of(second_cut - middle) >> 3;
            } else {
                left2 = len2 / 2;
                second_cut = middle + left2 * 8u;
                first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, second_cut});
                left1 = signed_of(first_cut - first) >> 3;
            }
            put(rt, frame.at(0u), second_cut);
            new_middle = call(rt, ctx, 0x08BFA134u,
                              {first_cut, middle, second_cut, static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
            const u32 moved = call(rt, ctx, 0x08BFA3E0u,
                                   {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
            put(rt, frame.at(0u), second_cut);
            tail_call(ctx, 0x08BFA3E0u,
                      {moved, second_cut, last, static_cast<u32>(len1 - left1), static_cast<u32>(len2 - left2), buffer, size, moved});
            return;
        }
        u32 parked_end = buffer;
        const s32 count = signed_of(last - middle) >> 3;
        for (s32 i = 0; i < count; ++i, parked_end += 8u) {
            const u32 low = word(rt, middle + i * 8u), high = word(rt, middle + i * 8u + 4u);
            put(rt, parked_end, low);
            put(rt, parked_end + 4u, high);
        }
        tail_call(ctx, 0x08BF9C34u, {first, middle, buffer, parked_end, last, buffer, size, extra});
        return;
    }
    if (signed_of(size) >= len1) {
        u32 parked_end = buffer;
        const s32 count = signed_of(middle - first) >> 3;
        for (s32 i = 0; i < count; ++i, parked_end += 8u) {
            const u32 low = word(rt, first + i * 8u), high = word(rt, first + i * 8u + 4u);
            put(rt, parked_end, low);
            put(rt, parked_end + 4u, high);
        }
        tail_call(ctx, 0x08BF9DBCu, {buffer, parked_end, middle, last, first, buffer, size, extra});
        return;
    }
    u32 first_cut, second_cut, new_middle;
    s32 left1, left2;
    if (len1 != 0) {
        left1 = len1 / 2;
        first_cut = first + left1 * 8u;
        second_cut = call(rt, ctx, 0x08BFA370u, {middle, last, first_cut});
        left2 = signed_of(second_cut - middle) >> 3;
    } else {
        left2 = len2 / 2;
        second_cut = middle + left2 * 8u;
        first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, second_cut});
        left1 = signed_of(first_cut - first) >> 3;
    }
    put(rt, frame.at(0u), second_cut);
    new_middle = call(rt, ctx, 0x08BFA134u,
                      {first_cut, middle, second_cut, static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
    const u32 moved = call(rt, ctx, 0x08BFA3E0u,
                           {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
    put(rt, frame.at(0u), second_cut);
    tail_call(ctx, 0x08BFA3E0u,
              {moved, second_cut, last, static_cast<u32>(len1 - left1), static_cast<u32>(len2 - left2), buffer, size, moved});
}

} // namespace st_08B73D9C_r2204
} // namespace gt::game

GT_DECOMP(0x08B73D9Cu, gt::game::st_08B73D9C_r2204::func_08B73D9C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7564Cu, gt::game::st_08B73D9C_r2204::func_08B7564C, gt::ReturnKind::Word);
GT_DECOMP(0x08B77D5Cu, gt::game::st_08B73D9C_r2204::func_08B77D5C, gt::ReturnKind::Void);
GT_DECOMP(0x08B8BF44u, gt::game::st_08B73D9C_r2204::func_08B8BF44, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA3E0u, gt::game::st_08B73D9C_r2204::func_08BFA3E0, gt::ReturnKind::Word);
