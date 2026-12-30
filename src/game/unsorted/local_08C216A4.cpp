// Functions that share the helpers of this file.
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- erase-shaped move: a0 = a vector (end pointer at +4), a1 = the destination iterator, a2 = the source iterator; the
// elements from a2 to the end are copied down one by one with `copy`, `finish(end, frame)` closes the range, and the end
// pointer drops by the moved span (rounded down to whole words); v0 = the destination.
void vector_move_down(Game &game, u32 vector, u32 destination, u32 source, u32 copy, u32 finish) {
    GT_FRAME(0x40u);
    const s32 count = static_cast<s32>(word(game, vector + 4u) - source) >> 2;
    u32 to = destination;
    u32 from = source;
    if (count > 0) {
        for (s32 index = 0; index != count;) {
            call_address(game, copy, {to, from});
            ++index;
            from += 4u;
            to += 4u;
        }
    }
    call_address(game, finish, {to, word(game, vector + 4u), frame.at(0)});
    const u32 span = (source - destination) & ~3u;
    put(game, vector + 4u, word(game, vector + 4u) - span);
}

// 0x08C215DC / 0x08C216A4 (a0 = a descriptor with a value at +8, a1 = a target): the object 0x08A6158C(a1) points at (null
// asserts with 0x08CB0284) is asked through its vtable slot 0x30; depending on the flag either 0x08A61DD4(a1, +8) runs first
// and a converted frame string (0x08A85B1C(frame + 4, full_argument)) or 0x08A85B1C(frame, plain_argument) is applied to a1 with
// 0x08A61584, and the string is released.
u32 flag_convert(Game &game, u32 descriptor, u32 target, bool full_when_set, u32 full_argument, u32 plain_argument) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    GT_LOCAL(Object_08A61584_1, local_4, 4u);
    const u32 holder = func_08A6158C(game, target);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const bool set = call_virtual(game, object, 0x30u, {object}).v0 != 0u;
    if (set == full_when_set) {
        set_cursor_to_index(game, target, word(game, descriptor + 8u));
        adhoc_new_integer_object(game, address_of(local_4), full_argument);
        func_08A61584(game, target, &local_4);
        return gt_core_holder_destroy(game, &local_4.holder);
    } else {
        adhoc_new_integer_object(game, address_of(local_0), plain_argument);
        func_08A61584(game, target, &local_0);
        return gt_core_holder_destroy(game, &local_0.holder);
    }
}

} // namespace

GT_FUNCTION(0x08C216A4u, Class_08CD2B60_convert_flag_false, Word, (Game &game, Ptr<Object_08A616BC> descriptor, Ptr<Object_08A61584> target)) {
    return flag_convert(game, descriptor, target, false, 0u, 1u);
}

GT_FUNCTION(0x08C24FDCu, erase_symbol_range, Void, (Game &game, Ptr<Object_08C24FDC> vector, u32 destination, u32 source)) {
    vector_move_down(game, vector, destination, source, 0x08A6A23Cu, 0x08C24F98u);
}

} // namespace gt::game
