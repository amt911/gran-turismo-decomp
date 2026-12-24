// Structured rewrites of functions from 08B8BF44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8BF44 {

using namespace gt::game::structured;

namespace {

// The original keeps a value in s0 across the calls of these functions; the callees read the caller's s-registers.
static u32 &kept_register_r2224(AllegrexContext &ctx) { return ctx.gpr[16]; }

} // namespace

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
    u32 &kept = kept_register_r2224(ctx);
    if (limit == 0u) {
        give(ctx, last);  // the delay slot of the jump to the heap sort passes last in a1 and leaves it in v0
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

// Reserves room for a1 words in the vector a0 {begin, end, capacity end}: more than 0x3FFFFFFF reports through 0x08B5ADDC;
// when the capacity is smaller it moves the elements to a new block, destroys and frees the old one and stores the new pointers.
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x3FFFFFFFu < count) {
        // The report leaves the requested count in a1 (and returns it in v0).
        call(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u});
        count = given(ctx);
    }
    const u32 limit = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(limit - begin) >> 2);
    give(ctx, capacity < count ? 1u : 0u);
    if (!(capacity < count)) return;
    const u32 end = word(rt, vector + 4u);
    const u32 bytes = count * 4u;
    const u32 size_words = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    call(rt, ctx, 0x08B856F4u, {begin, end, fresh, frame.at(0x0u)});
    call(rt, ctx, 0x08B856B0u, {word(rt, vector), word(rt, vector + 4u), frame.at(0x1u)});
    const u32 old = word(rt, vector);
    const u32 old_words = static_cast<u32>(signed_of(word(rt, vector + 8u) - old) >> 2);
    if (old != 0u) call(rt, ctx, 0x08A5BC54u, {old, old_words * 4u, 4u});
    const u32 new_end = fresh + size_words * 4u;
    put(rt, vector + 8u, fresh + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, fresh);
    give(ctx, new_end);
}

// Heap sift-down over 12-byte elements { value, string holder, flag byte }, then 0x08C35F34 sifts a copy of *a3 up.
// a0 = heap array, a1 = hole index, a2 = element count, a3 = the element being placed.
void func_08C36114(Runtime &rt, AllegrexContext &ctx) {
    const u32 heap = argument(ctx, 0);
    const u32 start = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 input = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), start);
    put(rt, frame.at(0x14u), input);
    u32 hole = start;
    u32 child = start * 2u + 2u;
    while (signed_of(child) < signed_of(count)) {
        const u32 right = heap + child * 12u;
        const u32 left_index = child - 1u;
        const u32 left = heap + left_index * 12u;
        u32 right_string = word(rt, right + 4u);
        if (right_string == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
        const u32 left_string = word(rt, left + 4u);
        if (left_string == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
        const s32 right_length = s32_at(rt, right_string + 0x14u);
        const s32 left_length = s32_at(rt, left_string + 0x14u);
        u32 chosen_index = left_index;
        u32 chosen = left;
        u32 value;
        if (right_length < left_length) {
            value = word(rt, left);
        } else {
            const u32 right_again = word(rt, right + 4u);
            if (right_again == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
            const u32 left_again = word(rt, left + 4u);
            if (left_again == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
            const s32 right_again_length = s32_at(rt, right_again + 0x14u);
            const s32 left_again_length = s32_at(rt, left_again + 0x14u);
            if (left_again_length < right_again_length) {
                value = word(rt, right);
                chosen_index = child;
                chosen = right;
            } else {
                const u32 right_value = word(rt, right);
                const u32 left_value = word(rt, left);
                if (signed_of(call(rt, ctx, guest::strcmp, {right_value, left_value})) < 0) {
                    value = left_value;
                } else {
                    value = right_value;
                    chosen_index = child;
                    chosen = right;
                }
            }
        }
        const u32 target = heap + hole * 12u;
        put(rt, target, value);
        if (target + 4u != chosen + 4u) call(rt, ctx, guest::holder_reset, {target + 4u, word(rt, chosen + 4u)});
        put8(rt, target + 8u, u8_at(rt, chosen + 8u));
        hole = chosen_index;
        child = chosen_index * 2u + 2u;
    }
    if (count == child) {
        const u32 last_index = child - 1u;
        const u32 last = heap + last_index * 12u;
        const u32 target = heap + hole * 12u;
        put(rt, target, word(rt, last));
        if (target + 4u != last + 4u) call(rt, ctx, guest::holder_reset, {target + 4u, word(rt, last + 4u)});
        put8(rt, target + 8u, u8_at(rt, last + 8u));
        hole = last_index;
    }
    const u32 copy = frame.at(0u);
    const u32 copy_string = frame.at(4u);
    put(rt, frame.at(0u), word(rt, input));
    call(rt, ctx, 0x08AAE214u, {copy_string, input + 4u});
    put8(rt, frame.at(8u), u8_at(rt, input + 8u));
    call(rt, ctx, 0x08C35F34u, {heap, hole, word(rt, frame.at(0x10u)), copy, copy_string});
    call(rt, ctx, guest::holder_destroy, {copy_string});
}

} // namespace st_08B8BF44
} // namespace gt::game

GT_DECOMP(0x08B8BF44u, gt::game::st_08B8BF44::func_08B8BF44, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA3E0u, gt::game::st_08B8BF44::func_08BFA3E0, gt::ReturnKind::Word);
GT_DECOMP(0x08C219C4u, gt::game::st_08B8BF44::func_08C219C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C36114u, gt::game::st_08B8BF44::func_08C36114, gt::ReturnKind::Word);
