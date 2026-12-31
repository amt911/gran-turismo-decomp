// Structured rewrites of functions from 088E1C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E1C04 {

using namespace gt::game::structured;

} // namespace st_088E1C04
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088E1C04;

// Calls the virtual +0x1C of the object at *a0 with (object, a1), then tail-calls the virtual +0x1C of the helper at
// a0+4 (if any) with (helper, a1, a2); v0 is the helper (zero when absent).
GT_FUNCTION(0x088E43D0u, forward_to_both_objects, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const Ptr<Object_088EB410> object = self->f0;
    call_virtual(game, object, 0x1Cu, {object, first});
    const Ptr<Object_088E43D0_helper> helper = self->partner;
    if (helper == 0u) {
        return;
    }
    const Ptr<Object_088E43D0_helper_table> helper_table = helper->method_table;
    const u32 target = helper_table->f1C;
    frame.close();
    call_address(game, target, {helper, first, second});
}

// Forwards to the virtual at +0x20 of the object the holder self points at (a1 untouched).
GT_FUNCTION(0x088E444Cu, func_088E444C, Word, (Game &game, Ptr<Object_088DE24C_2> self)) {
    const Ptr<Object_088EB410> object = self->f0;
    const Ptr<Object_088E444C_table> table = object->method_table;
    const u32 target = table->f20;
    return call_pointer(game, target, {object}).v0;
}

// Forwards to the virtual at +0x7C of the object the holder self points at with (object, index, 0, 0, 0, -1).
GT_FUNCTION(0x088E46BCu, forward_inactive_slot_to_session, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 index)) {
    const Ptr<Object_088EB410> object = self->f0;
    const Ptr<Object_088E444C_table> table = object->method_table;
    const u32 target = table->f7C;
    call_address(game, target, {object, index, 0u, 0u, 0u, 0xFFFFFFFFu});
}

// Forwards to the virtual at +0x80 of the object the holder points at.
GT_FUNCTION(0x088E46DCu, func_088E46DC, Word, (Game &game, Ptr<Object_088DE24C_2> holder, u32 first, u32 second, u32 third, u32 fourth)) {
    const Ptr<Object_088EB410> object = holder->f0;
    const Ptr<Object_088E444C_table> table = object->method_table;
    const u32 target = table->f80;
    low_word_before(game, table);
    return call_address(game, target, {object, first, second, third, fourth}).v0;
}

// Forwards to the virtual at +0x88 of the object the holder self points at.
GT_FUNCTION(0x088E4704u, func_088E4704, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 tail_argument)) {
    const Ptr<Object_088EB410> object = self->f0;
    const Ptr<Object_088E444C_table> table = object->method_table;
    const u32 target = table->f88;
    call_address(game, target, {object, tail_argument});
}

// True when the virtual +0x38 of the object the holder a0 points at answers non-zero and the object's bytes +0x525 and
// +0x526 are both non-zero.
GT_FUNCTION(0x088E4AA8u, is_query_true_and_both_flagged, Word, (Game &game, Ptr<Object_088DE24C_2> holder)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const Ptr<Object_088EB410> object = holder->f0;
    const u32 answer = call_virtual(game, object, 0x38u, {object}).v0;
    u32 result = 0u;
    if (answer != 0u) {
        const Ptr<Object_088EB410> current = holder->f0;
        if (current->is_flagged != 0u && current->companion_flag != 0u) result = 1u;
    }
    return result;
}

// Stores the five arguments into the words +0xB0..+0xC0 of the object the holder points at (re-reading the pointer per store);
// the result is the object pointer.
GT_FUNCTION(0x088E4B08u, set_callbacks_and_contexts, Void, (Game &game, Ptr<Object_088DE24C_2> holder, u32 first, u32 second, u32 third, Ptr<Object_08865F04_2> fourth, Ptr<Object_08862C90> fifth)) {
    holder->f0->children[3u].f10 = first;
    holder->f0->children[3u].f14 = second;
    holder->f0->children[3u].f18 = third;
    holder->f0->children[3u].f1C = fourth;
    const Ptr<Object_088EB410> object = holder->f0;
    object->children[3u].f20 = fifth;
}

// Under the lock at owner+0x1C8, copies the record at owner+0x178 (halfwords at +0/+2, words at +8/+0xC, sixteen words
// from +0x10) to a1, a2, a3 and t0; v0 = (word(a1) + 1) != 0.
GT_FUNCTION(0x088E4DFCu, copy_best_record, Void, (Game &game, Ptr<Object_088DE24C_2> holder, Ptr<u32> first_out, Ptr<Object_088E4DFC_2> pair_out, Ptr<u32> half_out, Ptr<u32> words_out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088EB410> object = holder->f0;
    gt_libc_page_heap_heap_lock(game, object + 0x1C8u);
    const Ptr<Object_088E4C28_second> record = address_of(object->second_record);
    *first_out = s16_at(game, record);
    const u32 pair_low = word(game, record + 8u);
    const u32 pair_high = word(game, record + 0xCu);
    pair_out->low = pair_low;
    pair_out->high = pair_high;
    *half_out = s16_at(game, record + 2u);
    for (u32 index = 0; index != 0x10u; ++index) {
        const u32 last_word = word(game, record + 0x10u + index * 4u);
        words_out[index] = last_word;
    }
    gt_libc_page_heap_heap_unlock(game, holder->f0 + 0x1C8u);
}

} // namespace gt::game

