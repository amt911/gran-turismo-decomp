// Structured rewrites of functions from 08A5F250 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Formats the 64-bit field at source+0x18 through a text stream on the stack and assigns the text to *result.
GT_FUNCTION(0x08A5F250u, hULong_to_string, Word, (Game &game, Ptr<hULong> result, Ptr<Object_08A5F250_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, stream, 4u);
    func_08AAB5DC(game, &stream);
    const u32 low = source->low_word;  // read before the call's delay slot stores a3
    append_unsigned_long(game, address_of(stream), 0u, low, source->high_word);
    const Ptr<u32> text = func_08AAB540(game, &stream);
    String_copy(game, pointer_cast<Object_08B88F44>(result), text);
    const u32 data = stream;
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 count = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (count <= 0) String_free_block(game, header);
    }
    return result;
}

// Tail call to 0x08A5F730 with build 1 and priority 0xFFFF.
GT_FUNCTION(0x08A5F780u, hUInt_enlist_at_start, Word, (Game &game)) {
    return hUInt_enlist_class(game, 1u, 0xFFFFu);
}

// Stores into the holder target a new bool object from 0x08A97A6C telling whether self+0x14 equals virtual slot 0x4C
// of the object at *holder (a null object is reported through 0x08A5BB7C), then destroys the temporary holder.
GT_FUNCTION(0x08A600E4u, compare_equal_2, Word, (Game &game, Ptr<Object_08A600E4> self, u32 target, u32, Ptr<Object_08A600E4_3> object_holder)) {
    const u32 object = object_holder->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 expected = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 actual = call_virtual(game, object, 0x4Cu, {object}).v0;
    adhoc_new_bool_object(game, address_of(local_0), expected == actual ? 1u : 0u);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Stores into the holder out a new bool object from 0x08A97A6C telling whether self+0x14 differs from virtual slot 0x4C
// of the object at *holder (a null object is reported through 0x08A5BB7C), then destroys the temporary holder.
GT_FUNCTION(0x08A60168u, compare_not_equal_2, Word, (Game &game, Ptr<Object_08A60168> self, u32 out, u32, Ptr<Object_08A60168_3> object_holder)) {
    const u32 object = object_holder->object_ref;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 mine = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 theirs = call_virtual(game, object, 0x4Cu, {object}).v0;
    adhoc_new_bool_object(game, address_of(local_0), mine != theirs ? 1u : 0u);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Tail call to 0x08A608E4 with the object at 0x08CFF1B8; v0 is preset to 0x08D00000.
GT_FUNCTION(0x08A60A84u, hUInt_fill_class, Word, (Game &game)) {
    return hUInt_register_members(game, g_huint_class);
}

// Tail call to 0x08A60BFC with build 1 and priority 0xFFFF.
GT_FUNCTION(0x08A60C4Cu, hThreadGroup_enlist_at_start, Word, (Game &game)) {
    return hThreadGroup_enlist_class(game, 1u, 0xFFFFu);
}

// Constructor of self: base init 0x08A76ACC, vtable 0x08CD2468, member +0x14 constructed by 0x08A61BC0, and the two-word
// ring at +0x18 pointing at itself; returns self+0x18.
GT_FUNCTION(0x08A60E10u, hThreadGroup_construct, Void, (Game &game, Ptr<hThreadGroup> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hThreadGroup;
    func_08A61BC0(game, address_of(self->holder), &g_empty_holder);
    const Ptr<Object_08C1F510> ring = self + 0x18u;
    self->list_head = ring;
    ring->next = ring;
}

// Tail call to 0x08A61310 with the object at 0x08CFF1D4; v0 is preset to 0x08D00000.
GT_FUNCTION(0x08A61438u, hThreadGroup_fill_class, Word, (Game &game)) {
    return hThreadGroup_register_members(game, g_hthreadgroup_class);
}

// Tail call to 0x08A619FC with build 1 and priority 0xFFFF.
GT_FUNCTION(0x08A61A78u, hThread_enlist_at_start, Word, (Game &game)) {
    return hThread_enlist_class(game, 1u, 0xFFFFu);
}

// Index of the element at self+0x38 in the table at self+0x34: 0 when the table is null, else
// (self+0x38 - table.owner+0x1C) / 4 with owner at table+0x30 (null owner is reported through 0x08A5BB7C).
GT_FUNCTION(0x08A61D78u, get_cursor_index, Word, (Game &game, Ptr<Object_08A61D78> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A61D78_table> table = self->f34;
    if (table == 0u) {
        return 0u;
    }
    const Ptr<Object_08A61D78_owner> owner = table->owner;
    const u32 end = self->end;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 base = owner->base;
    return static_cast<u32>(static_cast<s32>(end - base) >> 2);
}

// Tail call to 0x08A62010 with the object at 0x08CFF1F4; v0 is preset to 0x08D00000.
GT_FUNCTION(0x08A62170u, hThread_fill_class, Word, (Game &game)) {
    return hThread_register_members(game, g_hthread_class);
}

} // namespace gt::game
