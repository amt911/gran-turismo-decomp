// Functions that share the helpers of this file.
#include "gt/globals/08C88.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Moves the long-integer holder at `temporary` into `out`: resets `out` from its word unless they are the same, then destroys
// `temporary` and returns what that destroy left in v0.
static u32 move_holder(Game &game, u32 out, u32 temporary) {
    if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

} // namespace

// For count > 0: asks the object in `slot` (virtual +0x4C) for a text built over a default in a 0x100-byte buffer, and gives
// `out` a 64-bit integer object made from what 0x08930170 reads in it. Arguments: out holder, count, object slot.
GT_FUNCTION(0x0883BFE8u, MSpecDB_getCarCodeByIndex, Word, (Game &game, u32 out, u32 count, Ptr<Object_0883BFE8_2> slot)) {
    GT_FRAME(0x120u);
    GT_LOCAL(u8, local_10, 0x10u);
    if (static_cast<s32>(count) <= 0) return 0x08C90000u;
    GT_LOCAL(u32, holder, 0u);
    const u32 buffer = frame.at(4u);
    const u32 first = g_08C8821C;
    const u32 second = g_08C88220;
    const u32 third = g_08C88224;
    put(game, buffer, first);
    put(game, buffer + 4u, second);
    put(game, buffer + 8u, third);
    gt_libc_memset(game, &local_10, 0u, 0xF4u);
    const u32 object = slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = call_virtual(game, object, 0x4Cu, {object}).v0;
    func_0893119C(game, source, buffer, 0x100u);
    const u64 number = find_value_with_fallback(game, buffer);
    adhoc_new_long_object(game, &holder, 0u, static_cast<u32>(number), static_cast<u32>(number >> 32));
    return move_holder(game, out, address_of(holder));
}

// 0x0897BB68 (a0 = the object): set byte +0x88 = 1, run the object through 0x08977260, 0x089B17B8, 0x089FD934,
// 0x0897BB18 and 0x0897851C, then clear the bitmap range [object->+0x74:bit at +0x78, object->+0x7C:bit at +0x80),
// rewriting each word per bit; return 1 << the final bit index.
GT_FUNCTION(0x0897BB68u, reset_event_state, Word, (Game &game, Ptr<Object_089771F4> self)) {
    GT_FRAME(0x10u);
    put8(game, self + 0x88u, 1u);
    const Ptr<Object_08809BB0_1> first = func_08977260(game, pointer_cast<Object_08977260>(self));
    clear_widget_references(game, first);
    const u32 out = mEvent_the_class(game);
    destroy_nodes_of_class_locked(game, self, out);
    reset_two_holder_lists(game, self);
    Ptr<Object_0897876C_end_word> pointer = self->signal_waiter.node.f0;
    u32 bit = self->signal_waiter.node.f4;
    const Ptr<Object_0897876C_end_word> end = self->signal_waiter.node.f8.count;
    const u32 end_bit = self->signal_waiter.node.f8.interrupt_state;
    for (;;) {
        const u32 mask = 1u << (bit & 31u);
        if (pointer == end && bit == end_bit) return mask;
        pointer->f0[0u] &= ~mask;
        ++bit;
        if (bit == 0x20u) {
            ++pointer;
            bit = 0u;
        }
    }
}

// 0x089EFA48 (a0 = object): stores the two vtables, destroys the members at +0x244 and +0x240, releases the strings at
// +0x23C and +0x238 when they are not the shared empty representation 0x08D74FD0, and returns 0x089E2430(object)'s answer.
GT_FUNCTION(0x089EFA48u, mGraphFace_destroy_2, Word, (Game &game, Ptr<mGraphFace> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_mGraphFace;
    self->secondary_method_table = methods_08CBF2BC;
    gt_core_holder_destroy(game, self + 0x244u);
    gt_core_holder_destroy(game, self + 0x240u);
    const u32 strings[2] = {0x23Cu, 0x238u};
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 data = word(game, self + strings[index]);
        const u32 storage = data - 0xCu;
        if (storage == &g_empty_string_sentinel) continue;
        const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, storage);
    }
    return mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
}

// 0x08B10A7C (a0 = a tree owner, a1 = the keyed object): walks the list at a0+0x58 while the key at a1+0xF0/+0xF4 sorts
// after a node's signed range, then resets a1+4, sets its +0xA4 word to 2, inserts it, reads it back and tail-calls 0x08B28C74(a0+0x64).
GT_FUNCTION(0x08B10A7Cu, insert_by_key_and_signal, Void, (Game &game, Ptr<Object_08B10A7C> self, Ptr<Object_08AC0248_1> keyed)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B10A7C_list> list = self + 0x58u;
    const u32 key_low = word(game, keyed + 0xF0u);
    const u32 key_high = word(game, keyed + 0xF4u);
    Ptr<Object_08B10A7C_node> node = list->f4;
    if (node != 0u) {
        Ptr<Object_08B10A7C_range> range = node->range;
        for (;;) {
            const u32 low = range->low;
            const bool below = static_cast<s32>(key_low) < static_cast<s32>(low);
            const u32 high = range->fF4;
            if (below) break;
            const bool above_low = static_cast<s32>(low) < static_cast<s32>(key_low);
            const bool above_high = static_cast<s32>(key_high) < static_cast<s32>(high);
            if (!above_low && above_high) break;
            node = node->f8;
            if (node == 0u) break;
            range = node->range;
        }
    }
    const Ptr<Object_08ACD404_1> slot = address_of(keyed->lock);
    RecursiveLock_acquire(game, slot);
    put(game, keyed + 0xA4u, 2u);
    insert_node_before_2(game, pointer_cast<Object_08B1FC10>(list), pointer_cast<Object_0886B5A4>(node), keyed + 0x3Cu);
    RecursiveLock_release(game, slot);
    frame.close();
    signal_waiter_locked(game, self + 0x64u);
}

} // namespace gt::game
