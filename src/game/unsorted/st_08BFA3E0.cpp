// Structured rewrites of functions from 08BFA3E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BFA3E0 {

using namespace gt::game::structured;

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

GT_DECOMP(0x08C36114u, gt::game::st_08BFA3E0::func_08C36114, gt::ReturnKind::Word);
