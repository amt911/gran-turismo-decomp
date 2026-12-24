// Structured rewrites of functions from 08BFA3E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BFA3E0 {

using namespace gt::game::structured;

// Merges the sorted 8-byte elements [first, middle) and [middle, last) (lengths len1, len2) using buffer: a half that fits is
// parked and merged (0x08BF9DBC / 0x08BF9C34), else both are cut, the middle rotated, the left side merged by recursion
// and the right side by going round again.
void func_08BFA3E0(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    u32 middle = argument(ctx, 1);
    u32 last = argument(ctx, 2);
    s32 len1 = signed_of(argument(ctx, 3));
    s32 len2 = signed_of(argument(ctx, 4));
    const u32 buffer = argument(ctx, 5);
    const u32 size = argument(ctx, 6);
    u32 extra = argument(ctx, 7);
    for (;;) {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(4u), last);
        if (len2 < len1) {
            if (signed_of(size) >= len2) {
                u32 parked_end = buffer;
                const s32 count = signed_of(last - middle) >> 3;
                for (s32 i = 0; i < count; ++i, parked_end += 8u) {
                    const u32 low = word(rt, middle + i * 8u), high = word(rt, middle + i * 8u + 4u);
                    put(rt, parked_end, low);
                    put(rt, parked_end + 4u, high);
                }
                tail_call(ctx, 0x08BF9C34u, {first, middle, buffer, parked_end, word(rt, frame.at(4u)), buffer, size, extra});
                return;
            }
        } else if (signed_of(size) >= len1) {
            u32 parked_end = buffer;
            const s32 count = signed_of(middle - first) >> 3;
            for (s32 i = 0; i < count; ++i, parked_end += 8u) {
                const u32 low = word(rt, first + i * 8u), high = word(rt, first + i * 8u + 4u);
                put(rt, parked_end, low);
                put(rt, parked_end + 4u, high);
            }
            tail_call(ctx, 0x08BF9DBCu, {buffer, parked_end, middle, word(rt, frame.at(4u)), first, buffer, size, extra});
            return;
        }
        u32 first_cut;
        s32 left1, left2;
        if (len2 < len1) {
            left1 = len1 / 2;
            first_cut = first + left1 * 8u;
            const u32 found = call(rt, ctx, 0x08BFA370u, {middle, word(rt, frame.at(4u)), first_cut});
            put(rt, frame.at(0u), found);
            left2 = signed_of(found - middle) >> 3;
        } else {
            left2 = len2 / 2;
            const u32 cut = middle + left2 * 8u;
            put(rt, frame.at(0u), cut);
            first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, cut});
            left1 = signed_of(first_cut - first) >> 3;
        }
        const u32 new_middle =
            call(rt, ctx, 0x08BFA134u,
                 {first_cut, middle, word(rt, frame.at(0u)), static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
        const u32 moved = call(rt, ctx, 0x08BFA3E0u,
                               {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
        // The right side: the original jumps back to its own entry.
        first = moved;
        middle = word(rt, frame.at(0u));
        last = word(rt, frame.at(4u));
        len1 -= left1;
        len2 -= left2;
        extra = moved;
    }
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
    // The element is read again from its stack slot around the calls.
    const u32 element = word(rt, frame.at(0x14u));
    const u32 copy = frame.at(0u);
    const u32 copy_string = frame.at(4u);
    put(rt, frame.at(0u), word(rt, element));
    call(rt, ctx, 0x08AAE214u, {copy_string, element + 4u});
    const u32 element_again = word(rt, frame.at(0x14u));
    const u32 top = word(rt, frame.at(0x10u));
    put8(rt, frame.at(8u), u8_at(rt, element_again + 8u));
    call(rt, ctx, 0x08C35F34u, {heap, hole, top, copy, copy_string});
    call(rt, ctx, guest::holder_destroy, {copy_string});
}

} // namespace st_08BFA3E0
} // namespace gt::game

GT_DECOMP(0x08BFA3E0u, gt::game::st_08BFA3E0::func_08BFA3E0, gt::ReturnKind::Word);
GT_DECOMP(0x08C36114u, gt::game::st_08BFA3E0::func_08C36114, gt::ReturnKind::Word);
